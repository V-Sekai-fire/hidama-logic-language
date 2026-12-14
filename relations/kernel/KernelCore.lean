/-
WIP, NOT in the lakefile build yet: unify1_wf (WFFunc) fails to `decide` -- a seq/ite nesting issue in the
inlined body to pin with bodyTy diagnostics. Everything else (walk inlined, bind, atom cases) is written. -/
import KernelTerm
import TrustLean.MicroC.FuncEval
/-! unify, the capstone, inlined (calls are outside the WF subset). A term pair stack S holds pairs to unify; sub is
    the substitution; heap holds pair cells. Start minimal: atoms and variable-bind, no pair recursion yet. -/
namespace KernelCore
open TrustLean KernelTerm

private def v (x : String) : MicroCExpr := .varRef x
private def bin (op : MicroCBinOp) (l r : MicroCExpr) : MicroCExpr := .binOp op l r
private def k (n : UInt32) : MicroCExpr := .litU32 n
private def ret (r : Option (Value × List (List Value))) : Option Value := r.map Prod.fst
private def seqs : List MicroCStmt → MicroCStmt
  | [] => .skip
  | [s] => s
  | s :: r => .seq s (seqs r)

/-- Inline walk of local `nm` over `sub`: follow the chain until a non-var or unbound. Uses locals `nm`, x, go. -/
private def walkInto (nm : String) : MicroCStmt :=
  seqs [.assign "go" (k 1),
    .while_ (bin .eqOp (v "go") (k 1))
      (.ite (bin .eqOp (bin .band (v nm) (k 3)) (k 0))
        (.seq (.load "x" (v "sub") (bin .bshr (v nm) (k 2)))
          (.ite (bin .eqOp (v "x") (v nm)) (.assign "go" (k 0)) (.assign nm (v "x"))))
        (.assign "go" (k 0)))]

/-- unify1: unify two terms that are variables or atoms (no compound terms yet), binding into `sub`. -/
def unify1 : MicroCFunc where
  name := "unify1"; ret := .u32
  params := [("u0", .u32), ("w0", .u32), ("sub", .ptrU32)]
  locals := [("uu", .u32), ("ww", .u32), ("x", .u32), ("go", .u32)]
  body := seqs [
    .assign "uu" (v "u0"), walkInto "uu",
    .assign "ww" (v "w0"), walkInto "ww",
    .ite (bin .eqOp (v "uu") (v "ww")) (.return_ (some (k 1))) .skip,
    .ite (bin .eqOp (bin .band (v "uu") (k 3)) (k 0))
      (.seq (.store (v "sub") (bin .bshr (v "uu") (k 2)) (v "ww")) (.return_ (some (k 1)))) .skip,
    .ite (bin .eqOp (bin .band (v "ww") (k 3)) (k 0))
      (.seq (.store (v "sub") (bin .bshr (v "ww") (k 2)) (v "uu")) (.return_ (some (k 1)))) .skip,
    .return_ (some (k 0))]

theorem unify1_wf : WFFunc unify1 := by decide
theorem unify1_roundtrip : parseMicroCFunc (microCFuncToString unify1) = some unify1 :=
  master_func_roundtrip unify1 unify1_wf

end KernelCore
