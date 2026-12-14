import KernelTerm
import TrustLean.MicroC.FuncEval
import Anvil
import Capstone
/-! Self-hosting: lower a proved MicroC leaf (body `return <left-linear expr over the one u32
    param>`) to amd64 through lean-anvil, run it in-process (JIT), and check it against the proved
    semantics `evalFuncS32`, with Capstone decoding the emitted bytes. -/
open TrustLean Anvil

/-- Lower an expression to amd64 with the accumulator in `eax`, the single param in `edi`
    (SysV). Handles `varRef param`, `litU32`, and a left-linear spine of band/bor/bxor/add/sub
    (imm32) and bshl/bshr (imm8). Returns `none` outside that subset. -/
partial def lowerExpr (param : String) : MicroCExpr → Option (List UInt8)
  | .varRef p => if p == param then some X64.movEaxEdi else none
  | .litU32 n => some (X64.movImm32 .eax n)
  | .binOp op l r =>
    match lowerExpr param l, r with
    | some lc, .litU32 n =>
      let tail : Option (List UInt8) := match op with
        | .band => some (X64.andImm32 n) | .bor => some (X64.orImm32 n)
        | .bxor => some (X64.xorImm32 n) | .add => some (X64.addImm32 n)
        | .sub  => some (X64.subImm32 n) | .bshl => some (X64.shlImm8 n.toUInt8)
        | .bshr => some (X64.shrImm8 n.toUInt8) | _ => none
      tail.map (lc ++ ·)
    | _, _ => none
  | _ => none

/-- Lower a one-u32-parameter leaf whose body is `return e;` to amd64, with a trailing `ret`. -/
def lowerLeaf (f : MicroCFunc) : Option (List UInt8) :=
  match f.params, f.body with
  | [(p, .u32)], .return_ (some e) => (lowerExpr p e).map (· ++ X64.ret)
  | _, _ => none

/-- The proved semantics' result for a single u32 argument. -/
def refU32 (f : MicroCFunc) (x : UInt32) : Option UInt32 :=
  match evalFuncS32 8 f [.val (.w x)] with
  | some (.w n, _) => some n
  | _ => none

def samples : List UInt32 := [0, 1, 2, 5, 9, 37, 1000, 0x3FFFFFFF, 0xFFFFFFFF]

def check (name : String) (f : MicroCFunc) : IO Unit := do
  match lowerLeaf f with
  | none => IO.println s!"{name}: not in the lowerable subset"
  | some body =>
    IO.println s!"{name} -> amd64 ({body.length} bytes); Capstone:"
    for i in Capstone.disasm .x86 Capstone.Mode.b64 ⟨body.toArray⟩ 0 do
      IO.println s!"    {i.mnemonic} {i.ops}"
    let mut ok := true
    for x in samples do
      let prog := X64.movImm32 .edi x ++ body   -- load the arg, then the leaf
      let got := jitCall prog
      match refU32 f x with
      | some want => if got != want.toUInt64 then
          ok := false; IO.println s!"    MISMATCH x={x}: jit={got} proved={want}"
      | none => ok := false; IO.println s!"    no proved value for x={x}"
    IO.println s!"    {if ok then "OK" else "FAIL"}: JIT matches evalFuncS32 on {samples.length} inputs"

def main : IO Unit := do
  check "term_tag" KernelTerm.tagFn
  check "term_payload" KernelTerm.payloadFn
  check "enc_var" KernelTerm.encVarFn
  check "enc_atom" KernelTerm.encAtomFn
