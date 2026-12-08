-- SPDX-License-Identifier: Apache-2.0
import LeanSlang
/-!
# walk and unify, as a Slang kernel

The term machinery of microKanren over index-addressed buffers, since Slang has no recursion and no heap.

A term is one int with a 2-bit tag: `4v` a variable, `4k+1` an integer, `4s+2` a symbol, `4p+3` the pair `p`,
whose first and rest are `pairs[2p]` and `pairs[2p+1]`. `binding[v]` is the bound term plus one, or 0 for an
unbound variable. `unify` keeps an explicit work stack and takes a pair's first before its rest; it binds the
walked variable side as microKanren's unify does, and records each binding on the trail, so a failed unification
undoes its own bindings and leaves the substitution as it found it.

Buffers: `pairs`, `binding`, `work` and `trail` (int); `io`: `[a, b, result, trail top]`.
-/
namespace KanrenSlang
open LeanSlang
abbrev E := SlangExpr
instance : Add E := ⟨.bin "+"⟩
instance : Sub E := ⟨.bin "-"⟩
instance : Mul E := ⟨.bin "*"⟩
def v (n : String) : E := .var n
def n (k : Nat) : E := .var (toString k)
def call (f : String) (a : List E) : E := .call f a
def eq (a b : E) : E := .bin "==" a b
def ne (a b : E) : E := .bin "!=" a b
def gt (a b : E) : E := .bin ">" a b
def andE (a b : E) : E := .bin "&&" a b
def band (a b : E) : E := .bin "&" a b
def shr (a b : E) : E := .bin ">>" a b
def I : SlangType := .scalar .int
def at_ (buf : String) (i : E) : E := .index (v buf) i
def let1 (name : String) (e : E) : SlangStmt := .declare I name (some e)
def set (lhs rhs : E) : SlangStmt := .assign lhs rhs
def tag (t : E) : E := band t (n 3)
def payload (t : E) : E := shr t (n 2)

/-- Follows bindings until an unbound variable or a non-variable. -/
def walkFn : SlangFunctionDecl :=
  { retType := I, name := "walk", params := [{ name := "t0", type := I }]
    body := [
      let1 "t" (v "t0"), let1 "go" (n 1),
      .whileLoop (eq (v "go") (n 1)) [
        .ifThen (ne (tag (v "t")) (n 0)) [set (v "go") (n 0)] [
          let1 "b" (at_ "binding" (payload (v "t"))),
          .ifThen (eq (v "b") (n 0)) [set (v "go") (n 0)] [set (v "t") (v "b" - n 1)] ] ],
      .ret (some (v "t")) ] }

/-- Binds variable term `x` to `y` and records it on the trail. -/
def bindStmts (x y : E) : List SlangStmt :=
  [ set (at_ "binding" (payload x)) (y + n 1),
    set (at_ "trail" (v "tp")) (payload x),
    set (v "tp") (v "tp" + n 1) ]

/-- `plantNoUndo` (for the gate only) leaves a failed unification's bindings in place. -/
def unifyMain (plantNoUndo : Bool := false) : SlangFunctionDecl :=
  { attrs := [.shaderCompute, .numthreads 1 1 1], name := "main"
    params := [{ name := "tid", type := .vec .uint 3, semantic := .svDispatchThreadId }]
    body := [
      let1 "start" (at_ "io" (n 3)), let1 "tp" (v "start"), let1 "ok" (n 1), let1 "sp" (n 1),
      set (at_ "work" (n 0)) (at_ "io" (n 0)), set (at_ "work" (n 1)) (at_ "io" (n 1)),
      .whileLoop (andE (gt (v "sp") (n 0)) (eq (v "ok") (n 1))) [
        set (v "sp") (v "sp" - n 1),
        let1 "x" (call "walk" [at_ "work" (n 2 * v "sp")]),
        let1 "y" (call "walk" [at_ "work" (n 2 * v "sp" + n 1)]),
        .ifThen (ne (v "x") (v "y")) [
          .ifThen (eq (tag (v "x")) (n 0)) (bindStmts (v "x") (v "y")) [
            .ifThen (eq (tag (v "y")) (n 0)) (bindStmts (v "y") (v "x")) [
              .ifThen (andE (eq (tag (v "x")) (n 3)) (eq (tag (v "y")) (n 3))) [
                -- the rests below the firsts, so the firsts are taken first
                let1 "p" (payload (v "x")), let1 "q" (payload (v "y")),
                set (at_ "work" (n 2 * v "sp")) (at_ "pairs" (n 2 * v "p" + n 1)),
                set (at_ "work" (n 2 * v "sp" + n 1)) (at_ "pairs" (n 2 * v "q" + n 1)),
                set (at_ "work" (n 2 * v "sp" + n 2)) (at_ "pairs" (n 2 * v "p")),
                set (at_ "work" (n 2 * v "sp" + n 3)) (at_ "pairs" (n 2 * v "q")),
                set (v "sp") (v "sp" + n 2) ]
                [set (v "ok") (n 0)] ] ] ] [] ],
      -- a failed unification undoes its own bindings
      .ifThen (eq (v "ok") (n (if plantNoUndo then 2 else 0))) [
        .whileLoop (gt (v "tp") (v "start")) [
          set (v "tp") (v "tp" - n 1),
          set (at_ "binding" (at_ "trail" (v "tp"))) (n 0) ] ] [],
      set (at_ "io" (n 2)) (v "ok"), set (at_ "io" (n 3)) (v "tp") ] }

def bnd (k : Nat) (name : String) (t : SlangType) : SlangBinding :=
  { name, type := t, binding := some k, space := some 0 }

def unifyModule (plantNoUndo : Bool := false) : SlangShaderModule :=
  { globals := [ bnd 0 "pairs" (.rwBuf I), bnd 1 "binding" (.rwBuf I), bnd 2 "work" (.rwBuf I),
                 bnd 3 "trail" (.rwBuf I), bnd 4 "io" (.rwBuf I) ]
    functions := [walkFn, unifyMain plantNoUndo] }

end KanrenSlang
