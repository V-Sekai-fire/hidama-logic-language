import KernelTerm
import TrustLean.MicroC.FuncEval
/-! Toward unify, bottom-up. ext: bind a variable to a term by storing it into the substitution array at the
    variable's id -- the write counterpart to walk's read. -/
namespace KernelUnify
open TrustLean KernelTerm

private def v (x : String) : MicroCExpr := .varRef x
private def bin (op : MicroCBinOp) (l r : MicroCExpr) : MicroCExpr := .binOp op l r
private def k (n : UInt32) : MicroCExpr := .litU32 n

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

end KernelUnify
