/-
unify1: single-pair unify (variables and atoms, walk inlined, bind into `sub`). In the lakefile build
and emitted into kernel.c. Pair recursion is the next step (see PROGRESS.md). -/
import KernelTerm
import TrustLean.MicroC.FuncEval
/-! unify, the capstone, inlined (calls are outside the WF subset). `u0`/`w0` are two terms; `sub`
    is the substitution buffer. Start minimal: atoms and variable-bind, no pair recursion yet. -/
namespace KernelCore
open TrustLean KernelTerm

private def v (x : String) : MicroCExpr := .varRef x
private def bin (op : MicroCBinOp) (l r : MicroCExpr) : MicroCExpr := .binOp op l r
private def k (n : UInt32) : MicroCExpr := .litU32 n
private def seqs : List MicroCStmt → MicroCStmt
  | [] => .skip
  | [s] => s
  | s :: r => .seq s (seqs r)

/-- Inline walk of local `nm` over `sub`, as a flat list of atomic statements so that each lands as
    a non-seq left child when spliced into the body. Follows the chain until a non-var or unbound. -/
private def walkSteps (nm : String) : List MicroCStmt :=
  [.assign "go" (k 1),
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
  body := seqs (
    [.assign "uu" (v "u0")] ++ walkSteps "uu" ++
    [.assign "ww" (v "w0")] ++ walkSteps "ww" ++
    [.ite (bin .eqOp (v "uu") (v "ww")) (.return_ (some (k 1))) .skip,
     .ite (bin .eqOp (bin .band (v "uu") (k 3)) (k 0))
       (.seq (.store (v "sub") (bin .bshr (v "uu") (k 2)) (v "ww")) (.return_ (some (k 1)))) .skip,
     .ite (bin .eqOp (bin .band (v "ww") (k 3)) (k 0))
       (.seq (.store (v "sub") (bin .bshr (v "ww") (k 2)) (v "uu")) (.return_ (some (k 1)))) .skip,
     .return_ (some (k 0))])

theorem unify1_wf : WFFunc unify1 := by decide
theorem unify1_roundtrip : parseMicroCFunc (microCFuncToString unify1) = some unify1 :=
  master_func_roundtrip unify1 unify1_wf

private def w (n : UInt32) : Arg32 := .val (.w n)
private def ret (r : Option (Value × List (List Value))) : Option Value := r.map Prod.fst

/-- Two equal atoms (enc_atom 9 = 37) unify: return 1. -/
theorem unify1_atoms_unify :
    ret (evalFunc_u32 20 unify1 [w 37, w 37, .buf [0, 0, 0, 0, 0, 0]]) = some (.int 1) := by
  rw [evalFunc_u32_correct 20 unify1 _ unify1_wf]; decide

/-- Two different atoms (37 vs enc_atom 10 = 41) clash: return 0. -/
theorem unify1_atoms_clash :
    ret (evalFunc_u32 20 unify1 [w 37, w 41, .buf [0, 0, 0, 0, 0, 0]]) = some (.int 0) := by
  rw [evalFunc_u32_correct 20 unify1 _ unify1_wf]; decide

/-- An unbound variable (enc_var 5 = 20, sub[5] = 20 = itself) binds to the atom 37: the store lands
    at index 5 and the call returns 1. -/
theorem unify1_var_binds :
    evalFunc_u32 20 unify1 [w 20, w 37, .buf [0, 0, 0, 0, 0, 20]] =
      some (.int 1, [[.int 0, .int 0, .int 0, .int 0, .int 0, .int 37]]) := by
  rw [evalFunc_u32_correct 20 unify1 _ unify1_wf]; decide

end KernelCore
