# The MicroC kernel: progress and resume point

Building the microKanren kernel up from primitives as proved Trust-Lean MicroC functions, emitted to `kernel.c`
through the proved printer (no slangc). See `../notes/proved-kernel.md` for the plan.

## Done (proved, emitted, CI-green)

| function | what | proof |
| --- | --- | --- |
| `popcount` | SWAR population count (AMT index op) | `rfl` spec + `bv_decide` vs a 32-term reference |
| term accessors | `enc_var`/`enc_atom`/`term_tag`/`term_payload`, a tagged u32 term (low 2 bits tag) | `rfl` specs + `bv_decide` round-trips |
| `walk1` | one substitution dereference | wf + roundtrip + 3 behaviour theorems (evalFunc_u32) |
| `walk` | follow the substitution chain (loop of walk1) | wf + roundtrip + chain/unbound/atom theorems |
| `ext` | bind a variable: store a term at its id | wf + roundtrip + the store lands and the buffer holds it |
| `enc_pair`/`pair_car`/`pair_cdr` | compound terms on the heap | `bv_decide` tag/payload + heap-read theorems |
| `occurs` | does a variable occur in a term tree (stack walk of pairs) | wf + roundtrip + found/absent/self theorems |
| `unify1` | unify two variables/atoms, walk inlined, bind into `sub` (no pair recursion yet) | wf + roundtrip + atoms-unify/clash + var-binds theorems |

`bxor` is native (`MicroCBinOp.bxor`). 64-bit ints and floats are two u32 words, unified by bitwise word-compare
(Search.lean unify: `H(u+2)!=H(w+2) || H(u+3)!=H(w+3)`), so no wide or float types are needed; `CType.isScalar32`
is `u32|bool` only, so a kernel function cannot even declare one. All u32 + word-indexed buffers, so FlowRV (RISC-V)
and native agree.

## Next: pair recursion (unifyPairs)

`unify1` (KernelCore.lean) is in the lakefile build and emitted into `kernel.c` (13 funcs). The WF blocker is
fixed: `bodyTy`'s `.seq s1 s2` wants `!s1.isSeq`, so the body must be one right-nested chain of atomic
statements. The fix was `walkSteps : String -> List MicroCStmt` (a flat list of atomic stmts) spliced into the
body list, instead of a pre-combined `.seq` sitting as a non-tail list element.

Next, generalise `unify1` to compound terms: an outer `while` over a term-pair stack `S` (a `ptrU32` param, sp
index). Pop `(u, w)`; inline walk on each; cases as before plus: two pairs (tag 2) -> push `heap[car]/heap[car]`
and `heap[cdr]/heap[cdr]` onto `S` and continue; a variable against a pair -> inline `occurs` (a nested stack
walk over `oc`) before the `ext` store. Return 1 on an empty stack, 0 on clash/occurs failure. All inlined
pieces are proved standalone, so it is a transliteration. Prove with `evalFunc_u32` + `decide` on concrete
terms (two atoms, a var binds, a pair recurses, occurs blocks a cyclic bind), as for `unify1`.

Then stage 2 step 4 (notes/proved-kernel.md): point the runtime at the emitted set, delete EmitKanren/slangc,
confirm native and FlowRV agree.
