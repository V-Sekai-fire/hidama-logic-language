import KernelTerm
import KernelWalk
import KernelUnify
import KernelCore
import KernelSolve
import TrustLean.MicroC.FuncEval
import Anvil
import Capstone
/-! Self-hosting: a non-optimising MicroC -> amd64 compiler (lean-anvil), JIT-run and checked
    against the proved semantics `evalFuncS32`, with Capstone decoding the bytes. Every variable
    gets an 8-byte stack slot; eax is the accumulator, ecx a scratch, rdx a base pointer. -/
open TrustLean Anvil

/-- Compile an expression, leaving its value in eax. Buffers appear only as load/store bases. -/
partial def cExpr (slot : String → UInt32) : MicroCExpr → List Item
  | .litU32 n => [.raw (X64.movImm32 .eax n)]
  | .litBool b => [.raw (X64.movImm32 .eax (if b then 1 else 0))]
  | .varRef x => [.raw (X64.loadLocal (slot x))]
  | .binOp op l r =>
    let pre := cExpr slot l ++ [.raw X64.pushRax] ++ cExpr slot r
              ++ [.raw X64.movEcxEax, .raw X64.popRax]   -- eax = l, ecx = r
    let tail : List Item := match op with
      | .add => [.raw X64.addEaxEcx] | .sub => [.raw X64.subEaxEcx]
      | .mul => [.raw X64.imulEaxEcx]
      | .band => [.raw X64.andEaxEcx] | .bor => [.raw X64.orEaxEcx]
      | .bxor => [.raw X64.xorEaxEcx]
      | .bshl => [.raw X64.shlEaxCl] | .bshr => [.raw X64.shrEaxCl]
      | .eqOp => [.raw X64.cmpEaxEcx, .raw X64.seteAlZx]
      | .ltOp => [.raw X64.cmpEaxEcx, .raw X64.setbAlZx]
      | .land => [.raw X64.andEaxEcx]   -- operands are 0/1 (comparisons)
      | .lor  => [.raw X64.orEaxEcx]
    pre ++ tail
  | .unaryOp .lnot e => cExpr slot e ++ [.raw X64.testEaxEax, .raw X64.seteAlZx]
  | .unaryOp .neg e => cExpr slot e ++ [.raw X64.negEax]
  | _ => [.raw (X64.movImm32 .eax 0)]

def baseSlot (slot : String → UInt32) : MicroCExpr → UInt32
  | .varRef p => slot p | _ => 0

/-- Compile a statement to items, threading a fresh-label counter. -/
partial def cStmt (slot : String → UInt32) (n : Nat) : MicroCStmt → (List Item × Nat)
  | .skip => ([], n)
  | .assign x e => (cExpr slot e ++ [.raw (X64.storeLocal (slot x))], n)
  | .return_ (some e) => (cExpr slot e ++ [.raw X64.epilogue], n)
  | .return_ none => ([.raw X64.epilogue], n)
  | .seq a b => let (ca, n1) := cStmt slot n a; let (cb, n2) := cStmt slot n1 b; (ca ++ cb, n2)
  | .load x b i =>
    (cExpr slot i ++ [.raw (X64.loadPtrRdx (baseSlot slot b)), .raw X64.loadIdx,
      .raw (X64.storeLocal (slot x))], n)
  | .store b i v =>
    (cExpr slot i ++ [.raw X64.pushRax] ++ cExpr slot v
      ++ [.raw X64.movEcxEax, .raw X64.popRax, .raw (X64.loadPtrRdx (baseSlot slot b)),
          .raw X64.storeIdx], n)
  | .ite c t e =>
    let lElse := n; let lEnd := n + 1
    let (ct, n1) := cStmt slot (n + 2) t
    let (ce, n2) := cStmt slot n1 e
    (cExpr slot c ++ [.raw X64.testEaxEax, .jz lElse] ++ ct ++ [.jmp lEnd, .label lElse]
      ++ ce ++ [.label lEnd], n2)
  | .while_ c b =>
    let lTop := n; let lEnd := n + 1
    let (cb, n1) := cStmt slot (n + 2) b
    ([.label lTop] ++ cExpr slot c ++ [.raw X64.testEaxEax, .jz lEnd] ++ cb
      ++ [.jmp lTop, .label lEnd], n1)
  | _ => ([], n)

def argReg : Nat → X64.R64
  | 0 => .rdi | 1 => .rsi | 2 => .rdx | 3 => .rcx | 4 => .r8 | _ => .r9

/-- Compile a whole function to amd64 bytes. -/
def compileFunc (f : MicroCFunc) : List UInt8 :=
  let vars := (f.params ++ f.locals).map Prod.fst
  let slot : String → UInt32 := fun x => UInt32.ofNat (((vars.findIdx (· == x)) + 1) * 8)
  let frame := UInt32.ofNat (((vars.length * 8 + 15) / 16) * 16)
  let spills := (f.params.zipIdx).flatMap (fun (p, i) => [Item.raw (X64.loadParamToSlot (UInt32.ofNat i) (slot p.1))])
  let (body, _) := cStmt slot 0 f.body
  assemble ([.raw (X64.prologue frame)] ++ spills ++ body ++ [.raw X64.epilogue])

/-! ## Checking against the proved semantics. -/
def baOfU32 (cells : List UInt32) : ByteArray := ⟨(cells.flatMap Anvil.u32le).toArray⟩
partial def u32OfBa (b : ByteArray) : List UInt32 :=
  (List.range (b.size / 4)).map (fun i =>
    (b.get! (4*i)).toUInt32 ||| ((b.get! (4*i+1)).toUInt32 <<< 8)
    ||| ((b.get! (4*i+2)).toUInt32 <<< 16) ||| ((b.get! (4*i+3)).toUInt32 <<< 24))

def v32w : V32 → UInt32 | .w n => n | _ => 0

/-- Run `f` by JIT (argv in param order, buffer pointers at their slots) and by `evalFuncS32`;
    compare return value and buffer contents. -/
def runBoth (f : MicroCFunc) (scalars : List UInt32) (buffers : List (List UInt32)) :
    IO (Bool × String) := do
  let code := compileFunc f
  let sc := scalars.toArray; let bf := buffers.toArray
  let mut argv : Array UInt32 := #[]
  let mut bufBAs : Array ByteArray := #[]
  let mut bufPos : Array UInt32 := #[]
  let mut evArgs : Array Arg32 := #[]
  let mut si := 0; let mut bi := 0
  for (p, idx) in f.params.zipIdx do
    if p.2 == .ptrU32 then
      argv := argv.push 0
      bufBAs := bufBAs.push (baOfU32 (bf[bi]!))
      bufPos := bufPos.push (UInt32.ofNat idx)
      evArgs := evArgs.push (.buf (bf[bi]!)); bi := bi + 1
    else
      argv := argv.push (sc[si]!)
      evArgs := evArgs.push (.val (.w (sc[si]!))); si := si + 1
  let jitRet := jitRun ⟨code.toArray⟩ argv bufBAs bufPos
  let jitBufs := bufBAs.toList.map u32OfBa
  match evalFuncS32 4096 f evArgs.toList with
  | some (rv, rbufs) =>
    let wantBufs := rbufs.map (·.map v32w)
    let ok := jitRet == (v32w rv).toUInt64 && jitBufs == wantBufs
    return (ok, s!"ret jit={jitRet} proved={v32w rv}; bufs {if jitBufs == wantBufs then "match" else s!"DIFFER jit={jitBufs} want={wantBufs}"}")
  | none => return (false, "evalFuncS32 = none")

def check (name : String) (f : MicroCFunc) (cases : List (List UInt32 × List (List UInt32))) :
    IO Unit := do
  let code := compileFunc f
  IO.println s!"{name} -> amd64 ({code.length} bytes); Capstone:"
  for i in Capstone.disasm .x86 Capstone.Mode.b64 ⟨code.toArray⟩ 0 do
    IO.println s!"    {i.mnemonic} {i.ops}"
  let mut ok := true
  for (sc, bufs) in cases do
    let (good, msg) ← runBoth f sc bufs
    if !good then ok := false; IO.println s!"    FAIL {sc}: {msg}"
  IO.println s!"    {if ok then "OK" else "FAIL"}: JIT matches evalFuncS32 on {cases.length} cases"

/-- Lift goal bytecode back to a microKanren goal string: the inverse of the encoding.
    Terms: tag 0 = variable `_id`, tag 1 = atom (literal). -/
def termStr (t : UInt32) : String :=
  if t &&& 3 == 0 then s!"_{t >>> 2}" else if t &&& 3 == 1 then s!"{t >>> 2}" else s!"#{t}"
partial def goalStr (g : Array UInt32) (p : Nat) : String :=
  match g[p]! with
  | 0 => "succeed"
  | 1 => s!"({termStr g[p+1]!} == {termStr g[p+2]!})"
  | 2 => s!"({goalStr g g[p+1]!.toNat} && {goalStr g g[p+2]!.toNat})"
  | _ => s!"({goalStr g g[p+1]!.toNat} || {goalStr g g[p+2]!.toNat})"

def main : IO Unit := do
  -- walk1(t, sub): tag-0 var walks via sub; atoms/bound stay.
  check "walk1" KernelWalk.walk1
    [([20], [[0,0,0,0,0,37]]), ([20], [[0,0,0,0,0,20]]), ([37], [[0,0,0,0,0,0]])]
  -- walk(t0, sub): follow the chain (0x400000? no — plain cells).
  check "walk" KernelWalk.walk
    [([0], [[8, 12, 37, 0]]), ([37], [[0,0,0,0]])]
  -- ext(var, val, sub): bind var 5 (enc_var 5 = 20) to atom 37; writes sub[5], returns 1.
  check "ext" KernelUnify.ext [([20, 37], [[0,0,0,0,0,0]])]
  -- occurs(vid, t0, oc, heap)
  check "occurs" KernelUnify.occurs
    [([3, 10], [[0,0],[0,0,12,37]]), ([5, 10], [[0,0],[0,0,12,37]])]
  -- unify1(u0, w0, sub): atoms unify/clash; a var binds.
  check "unify1" KernelCore.unify1
    [([37,37],[[0,0,0,0,0,0]]), ([37,41],[[0,0,0,0,0,0]]), ([20,37],[[0,0,0,0,0,20]])]
  -- microKanren `fresh`: counter[0]=5 -> returns enc_var 5 = 20, counter bumped to 6.
  check "fresh" KernelSolve.freshFn [([], [[5]]), ([], [[0]])]
  -- microKanren search. Terms: enc_var 0 = 0; enc_atom 5 = 21, 6 = 25.
  -- (q == 5) || (q == 6)  -> two answers [21, 25]
  check "solve: disj" KernelSolve.solve
    [([0, 1, 4], [[3,3,6, 1,0,21, 1,0,25], [0], [0,0,0,0], List.replicate 12 0, [0,0,0,0,0,0], [0,0,0,0]])]
  -- (q == 5) && (q == 6)  -> no answer
  check "solve: conj-fail" KernelSolve.solve
    [([0, 1, 4], [[2,3,6, 1,0,21, 1,0,25], [0], [0,0,0,0], List.replicate 12 0, [0,0,0,0,0,0], [0,0,0,0]])]
  -- (q == 5) && (q == 5)  -> one answer [21]
  check "solve: conj-ok" KernelSolve.solve
    [([0, 1, 4], [[2,3,6, 1,0,21, 1,0,21], [0], [0,0,0,0], List.replicate 12 0, [0,0,0,0,0,0], [0,0,0,0]])]
  -- Show the actual answers produced (decode enc_atom a = (a<<2)|1 -> a).
  match evalFuncS32 4096 KernelSolve.solve [.val (.w 0), .val (.w 1), .val (.w 4),
      .buf [3,3,6, 1,0,21, 1,0,25], .buf [0], .buf [0,0,0,0], .buf (List.replicate 12 0),
      .buf [0,0,0,0,0,0], .buf [0,0,0,0]] with
  | some (rv, bufs) =>
      let out := (bufs.getLast!).map (fun x => match x with | .w n => (n >>> 2) | _ => 0)
      IO.println s!"solve (q==5)||(q==6): count={match rv with | .w n => n | _ => 0}, decoded answers (first {match rv with | .w n => n | _ => 0}) = {out}"
  | none => IO.println "none"
  IO.println "-- decompile the goal bytecode (the program embedded in the executable) back to microKanren:"
  IO.println s!"   [3,3,6,1,0,21,1,0,25] = {goalStr #[3,3,6,1,0,21,1,0,25] 0}"
  IO.println s!"   [2,3,6,1,0,21,1,0,25] = {goalStr #[2,3,6,1,0,21,1,0,25] 0}"
