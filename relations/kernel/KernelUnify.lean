import KernelTerm
import TrustLean.MicroC.FuncEval
/-! Toward unify, bottom-up. ext: bind a variable to a term by storing it into the substitution array at the
    variable's id -- the write counterpart to walk's read. -/
namespace KernelUnify
open TrustLean KernelTerm

private def v (x : String) : MicroCExpr := .varRef x
private def bin (op : MicroCBinOp) (l r : MicroCExpr) : MicroCExpr := .binOp op l r
private def k (n : UInt32) : MicroCExpr := .litU32 n
private def ret (r : Option (Value × List (List Value))) : Option Value := r.map Prod.fst

/-- ext: bind variable `var` to term `val` by storing `val` at the variable's id in `sub`; return 1 (success). -/
def ext : MicroCFunc where
  name := "ext"; ret := .u32
  params := [("var", .u32), ("val", .u32), ("sub", .ptrU32)]
  locals := []
  body := .seq (.store (v "sub") (bin .bshr (v "var") (k 2)) (v "val")) (.return_ (some (k 1)))

theorem ext_wf : WFFunc ext := by decide
theorem ext_roundtrip : parseMicroCFunc (microCFuncToString ext) = some ext :=
  master_func_roundtrip ext ext_wf

private def w (n : UInt32) : Arg32 := .val (.w n)

/-- Binding variable 5 (enc_var 5 = 20) to the atom enc_atom 9 = 37 writes 37 at index 5 and returns 1. -/
theorem ext_binds :
    evalFunc_u32 1 ext [w 20, w 37, .buf [0, 0, 0, 0, 0, 0]] =
      some (.int 1, [[.int 0, .int 0, .int 0, .int 0, .int 0, .int 37]]) := by
  rw [evalFunc_u32_correct 1 ext _ ext_wf]; decide


/-- A pair term: tag 2, payload a heap index. The pair's car is heap[idx], its cdr heap[idx+1]. -/
def encPair (idx : UInt32) : UInt32 := (idx <<< 2) ||| 2
theorem encPair_tag (i : UInt32) (h : i < 0x40000000) : tagOf (encPair i) = 2 := by
  simp only [tagOf, encPair]; bv_decide
theorem encPair_payload (i : UInt32) (h : i < 0x40000000) : payload (encPair i) = i := by
  simp only [payload, encPair]; bv_decide

def encPairFn : MicroCFunc where
  name := "enc_pair"; ret := .u32; params := [("idx", .u32)]; locals := []
  body := .return_ (some (bin .bor (bin .bshl (v "idx") (k 2)) (k 2)))
def carFn : MicroCFunc where
  name := "pair_car"; ret := .u32; params := [("p", .u32), ("heap", .ptrU32)]; locals := [("x", .u32)]
  body := .seq (.load "x" (v "heap") (bin .bshr (v "p") (k 2))) (.return_ (some (v "x")))
def cdrFn : MicroCFunc where
  name := "pair_cdr"; ret := .u32; params := [("p", .u32), ("heap", .ptrU32)]; locals := [("x", .u32)]
  body := .seq (.load "x" (v "heap") (bin .add (bin .bshr (v "p") (k 2)) (k 1))) (.return_ (some (v "x")))

theorem encPairFn_wf : WFFunc encPairFn := by decide
theorem carFn_wf : WFFunc carFn := by decide
theorem cdrFn_wf : WFFunc cdrFn := by decide
theorem carFn_roundtrip : parseMicroCFunc (microCFuncToString carFn) = some carFn :=
  master_func_roundtrip carFn carFn_wf

theorem encPairFn_spec (idx : UInt32) : evalFuncS32 64 encPairFn [.val (.w idx)] = some (.w (encPair idx), []) := by rfl
/-- A pair at heap index 3 (enc_pair 3 = 14): its car is heap[3], its cdr heap[4]. -/
theorem carFn_reads : ret (evalFunc_u32 1 carFn [w 14, .buf [0, 0, 0, 55, 66]]) = some (.int 55) := by
  rw [evalFunc_u32_correct 1 carFn _ carFn_wf]; decide
theorem cdrFn_reads : ret (evalFunc_u32 1 cdrFn [w 14, .buf [0, 0, 0, 55, 66]]) = some (.int 66) := by
  rw [evalFunc_u32_correct 1 cdrFn _ cdrFn_wf]; decide

end KernelUnify
