import KernelTerm
import TrustLean.MicroC.FuncEval
/-! walk1: one substitution dereference, the unit step the full walk loops. A substitution is a u32 array indexed by
    a variable's id; an unbound variable holds itself. walk1 t sub = sub[id] if t is a bound variable, else t. -/
namespace KernelWalk
open TrustLean KernelTerm

private def v (x : String) : MicroCExpr := .varRef x
private def bin (op : MicroCBinOp) (l r : MicroCExpr) : MicroCExpr := .binOp op l r
private def k (n : UInt32) : MicroCExpr := .litU32 n

def walk1 : MicroCFunc where
  name := "walk1"; ret := .u32
  params := [("t", .u32), ("sub", .ptrU32)]
  locals := [("x", .u32)]
  body :=
    .ite (bin .eqOp (bin .band (v "t") (k 3)) (k 0))
      (.seq (.load "x" (v "sub") (bin .bshr (v "t") (k 2)))
        (.ite (bin .eqOp (v "x") (v "t"))
          (.return_ (some (v "t")))
          (.return_ (some (v "x")))))
      (.return_ (some (v "t")))

theorem walk1_wf : WFFunc walk1 := by decide
theorem walk1_roundtrip : parseMicroCFunc (microCFuncToString walk1) = some walk1 :=
  master_func_roundtrip walk1 walk1_wf


private def w (n : UInt32) : Arg32 := .val (.w n)
private def ret (r : Option (Value × List (List Value))) : Option Value := r.map Prod.fst

/-- A bound variable (id 5, enc_var 5 = 20) dereferences to its binding (enc_atom 9 = 37). -/
theorem walk1_bound : ret (evalFunc_u32 1 walk1 [w 20, .buf [0, 0, 0, 0, 0, 37]]) = some (.int 37) := by
  rw [evalFunc_u32_correct 1 walk1 _ walk1_wf]; decide
/-- An unbound variable (sub[5] = 20 = itself) walks to itself. -/
theorem walk1_unbound : ret (evalFunc_u32 1 walk1 [w 20, .buf [0, 0, 0, 0, 0, 20]]) = some (.int 20) := by
  rw [evalFunc_u32_correct 1 walk1 _ walk1_wf]; decide
/-- A non-variable (enc_atom 9 = 37, tag 1) is returned unchanged. -/
theorem walk1_atom : ret (evalFunc_u32 1 walk1 [w 37, .buf [0, 0, 0, 0, 0, 0]]) = some (.int 37) := by
  rw [evalFunc_u32_correct 1 walk1 _ walk1_wf]; decide


/-- walk: follow the substitution chain to its end -- a variable's binding, then that binding's, until a
    non-variable or an unbound variable. The loop of walk1 over a local `t` (parameters are not assignable), with a
    `go` flag (MicroC has no break). -/
def walk : MicroCFunc where
  name := "walk"; ret := .u32
  params := [("t0", .u32), ("sub", .ptrU32)]
  locals := [("t", .u32), ("x", .u32), ("go", .u32)]
  body :=
    .seq (.assign "t" (v "t0"))
    (.seq (.assign "go" (.litU32 1))
      (.seq
        (.while_ (bin .eqOp (v "go") (k 1))
          (.ite (bin .eqOp (bin .band (v "t") (k 3)) (k 0))
            (.seq (.load "x" (v "sub") (bin .bshr (v "t") (k 2)))
              (.ite (bin .eqOp (v "x") (v "t"))
                (.assign "go" (.litU32 0))
                (.assign "t" (v "x"))))
            (.assign "go" (.litU32 0))))
        (.return_ (some (v "t")))))

theorem walk_wf : WFFunc walk := by decide
theorem walk_roundtrip : parseMicroCFunc (microCFuncToString walk) = some walk :=
  master_func_roundtrip walk walk_wf
