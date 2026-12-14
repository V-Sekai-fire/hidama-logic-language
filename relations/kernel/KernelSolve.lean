import KernelTerm
import TrustLean.MicroC.FuncEval
/-! The microKanren engine as proved MicroC, emitted by the proved printer. `fresh` allocates a
    logic variable; `solve` is a defunctionalized DFS (choice-point stack = mplus/disj, continuation
    list = bind/conj, a binding trail for backtracking, unify/walk inlined). Goal bytecode in `goal`:
    [0]=succeed, [1,u,w]=(== u w), [2,g1,g2]=conj, [3,g1,g2]=disj. Collects var-0's value per
    solution into `out`; returns the count. -/
namespace KernelSolve
open TrustLean KernelTerm

private def v (x : String) : MicroCExpr := .varRef x
private def bin (op : MicroCBinOp) (l r : MicroCExpr) : MicroCExpr := .binOp op l r
private def k (n : UInt32) : MicroCExpr := .litU32 n
private def addE a b := bin .add a b
private def subE a b := bin .sub a b
private def mulE a b := bin .mul a b
private def shlE a b := bin .bshl a b
private def shrE a b := bin .bshr a b
private def bandE a b := bin .band a b
private def eqE a b := bin .eqOp a b
private def ltE a b := bin .ltOp a b
private def seqs : List MicroCStmt → MicroCStmt
  | [] => .skip | [x] => x | x :: r => .seq x (seqs r)

def freshFn : MicroCFunc where
  name := "fresh"; ret := .u32
  params := [("counter", .ptrU32)]; locals := [("i", .u32)]
  body := .seq (.load "i" (v "counter") (k 0))
    (.seq (.store (v "counter") (k 0) (addE (v "i") (k 1)))
      (.return_ (some (shlE (v "i") (k 2)))))

theorem freshFn_wf : WFFunc freshFn := by decide
theorem freshFn_roundtrip : parseMicroCFunc (microCFuncToString freshFn) = some freshFn :=
  master_func_roundtrip freshFn freshFn_wf

private def walkSteps (dst : String) (srcE : MicroCExpr) : List MicroCStmt :=
  [.assign dst srcE, .assign "fl" (k 1),
    .while_ (eqE (v "fl") (k 1))
      (.ite (eqE (bandE (v dst) (k 3)) (k 0))
        (.seq (.load "x" (v "sub") (shrE (v dst) (k 2)))
          (.ite (eqE (v "x") (v dst)) (.assign "fl" (k 0)) (.assign dst (v "x"))))
        (.assign "fl" (k 0)))]

private def succeed : MicroCStmt :=
  .ite (eqE (v "kp") (k 0))
    (seqs (walkSteps "val" (k 0) ++ [
      .ite (ltE (v "ans") (v "cap"))
        (seqs [.store (v "out") (v "ans") (v "val"), .assign "ans" (addE (v "ans") (k 1))]) .skip,
      .assign "inner" (k 0)]))
    (seqs [.load "g" (v "kk") (mulE (v "kp") (k 2)),
      .load "kp" (v "kk") (addE (mulE (v "kp") (k 2)) (k 1))])

def solve : MicroCFunc where
  name := "solve"; ret := .u32
  params := [("root", .u32), ("nvars", .u32), ("cap", .u32),
    ("goal", .ptrU32), ("sub", .ptrU32), ("tr", .ptrU32), ("cp", .ptrU32), ("kk", .ptrU32),
    ("out", .ptrU32)]
  locals := (["i","ans","csp","tsp","ksp","g","kp","mark","tag","go","inner",
    "u","w","uu","ww","x","fl","id","val","ok"].map (·, CType.u32))
  body := seqs [
    .assign "i" (k 0),
    .while_ (ltE (v "i") (v "nvars"))
      (seqs [.store (v "sub") (v "i") (shlE (v "i") (k 2)), .assign "i" (addE (v "i") (k 1))]),
    .assign "ans" (k 0), .assign "csp" (k 0), .assign "tsp" (k 0), .assign "ksp" (k 1),
    .store (v "cp") (k 0) (v "root"), .store (v "cp") (k 1) (k 0), .store (v "cp") (k 2) (k 0),
    .assign "csp" (k 1), .assign "go" (k 1),
    .while_ (eqE (v "go") (k 1))
      (.ite (eqE (v "csp") (k 0)) (.assign "go" (k 0))
        (seqs [
          .assign "csp" (subE (v "csp") (k 1)),
          .load "g" (v "cp") (mulE (v "csp") (k 3)),
          .load "kp" (v "cp") (addE (mulE (v "csp") (k 3)) (k 1)),
          .load "mark" (v "cp") (addE (mulE (v "csp") (k 3)) (k 2)),
          .while_ (ltE (v "mark") (v "tsp"))
            (seqs [.assign "tsp" (subE (v "tsp") (k 1)), .load "id" (v "tr") (v "tsp"),
              .store (v "sub") (v "id") (shlE (v "id") (k 2))]),
          .assign "inner" (k 1),
          .while_ (eqE (v "inner") (k 1))
            (seqs [.load "tag" (v "goal") (v "g"),
              .ite (eqE (v "tag") (k 0)) succeed
              (.ite (eqE (v "tag") (k 1))
                (seqs ([
                  .load "u" (v "goal") (addE (v "g") (k 1)),
                  .load "w" (v "goal") (addE (v "g") (k 2))] ++ walkSteps "uu" (v "u")
                  ++ walkSteps "ww" (v "w") ++ [
                  .ite (eqE (v "uu") (v "ww")) (.assign "ok" (k 1))
                    (.ite (eqE (bandE (v "uu") (k 3)) (k 0))
                      (seqs [.assign "id" (shrE (v "uu") (k 2)), .store (v "sub") (v "id") (v "ww"),
                        .store (v "tr") (v "tsp") (v "id"), .assign "tsp" (addE (v "tsp") (k 1)),
                        .assign "ok" (k 1)])
                      (.ite (eqE (bandE (v "ww") (k 3)) (k 0))
                        (seqs [.assign "id" (shrE (v "ww") (k 2)), .store (v "sub") (v "id") (v "uu"),
                          .store (v "tr") (v "tsp") (v "id"), .assign "tsp" (addE (v "tsp") (k 1)),
                          .assign "ok" (k 1)])
                        (.assign "ok" (k 0)))),
                  .ite (eqE (v "ok") (k 1)) succeed (.assign "inner" (k 0))]))
                (.ite (eqE (v "tag") (k 2))
                  (seqs [.load "w" (v "goal") (addE (v "g") (k 2)),
                    .store (v "kk") (mulE (v "ksp") (k 2)) (v "w"),
                    .store (v "kk") (addE (mulE (v "ksp") (k 2)) (k 1)) (v "kp"),
                    .assign "kp" (v "ksp"), .assign "ksp" (addE (v "ksp") (k 1)),
                    .load "g" (v "goal") (addE (v "g") (k 1))])
                  (seqs [.load "w" (v "goal") (addE (v "g") (k 2)),
                    .store (v "cp") (mulE (v "csp") (k 3)) (v "w"),
                    .store (v "cp") (addE (mulE (v "csp") (k 3)) (k 1)) (v "kp"),
                    .store (v "cp") (addE (mulE (v "csp") (k 3)) (k 2)) (v "tsp"),
                    .assign "csp" (addE (v "csp") (k 1)),
                    .load "g" (v "goal") (addE (v "g") (k 1))])))])])),
    .return_ (some (v "ans"))]

theorem solve_wf : WFFunc solve := by decide
theorem solve_roundtrip : parseMicroCFunc (microCFuncToString solve) = some solve :=
  master_func_roundtrip solve solve_wf

/-! Behaviour (optional-oracle tier: `native_decide`). The engine runs a real query. Terms:
    enc_var 0 = 0; enc_atom 5 = 21, 6 = 25. -/
private def ans (r : Option (Value × List (List Value))) : Option Value := r.map Prod.fst
private def q (goal : List UInt32) : List Arg32 :=
  [.val (.w 0), .val (.w 1), .val (.w 4), .buf goal, .buf [0], .buf [0,0,0,0],
   .buf (List.replicate 12 0), .buf [0,0,0,0,0,0], .buf [0,0,0,0]]
/-- `(q == 5) || (q == 6)` has two solutions. -/
theorem solve_disj : ans (evalFunc_u32 200 solve (q [3,3,6, 1,0,21, 1,0,25])) = some (.int 2) := by
  rw [evalFunc_u32_correct 200 solve _ solve_wf]; native_decide
/-- `(q == 5) && (q == 6)` has none (a clash). -/
theorem solve_conj_fail : ans (evalFunc_u32 200 solve (q [2,3,6, 1,0,21, 1,0,25])) = some (.int 0) := by
  rw [evalFunc_u32_correct 200 solve _ solve_wf]; native_decide
/-- `(q == 5) && (q == 5)` has one. -/
theorem solve_conj_ok : ans (evalFunc_u32 200 solve (q [2,3,6, 1,0,21, 1,0,21])) = some (.int 1) := by
  rw [evalFunc_u32_correct 200 solve _ solve_wf]; native_decide

end KernelSolve
