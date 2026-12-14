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

`bxor` is native (`MicroCBinOp.bxor`). 64-bit ints and floats are two u32 words, unified by bitwise word-compare
(Search.lean unify: `H(u+2)!=H(w+2) || H(u+3)!=H(w+3)`), so no wide or float types are needed; `CType.isScalar32`
is `u32|bool` only, so a kernel function cannot even declare one. All u32 + word-indexed buffers, so FlowRV (RISC-V)
and native agree.

## Next: unify (must inline walk/ext/occurs)

Finding (2026-12-14): `.call` is outside the proved-printer WF subset -- `bodyTy` rejects a `call` statement
(Typed.lean: "Arrays, calls and return are outside the subset"). So `unify` cannot call `walk`/`ext`/`occurs`; it
must **inline** them. It is therefore one large self-contained MicroC function with nested loops:

- an outer loop over a stack `S` of term pairs (sp);
- pop `(u, w)`; inline `walk` on each (a nested while following the substitution `sub`);
- cases: both the same variable -> continue; one a variable -> inline `occurs` (a nested stack walk) if the other
  is a pair, then inline `ext` (a store); different tags -> fail; two atoms -> compare payloads; two pairs -> push
  car/car and cdr/cdr onto `S`;
- return 1 on an empty stack, 0 on a clash/occurs failure.

Buffers as `ptrU32` params: `S` (term-pair stack), `sub` (substitution), `heap` (pair cells), `oc` (occurs stack).
Prove behaviour with `evalFunc_u32` + `decide` on concrete terms (two atoms unify/clash; a variable binds; a pair
recurses; occurs blocks a cyclic bind), the idiom used for `walk`/`occurs`. All the inlined pieces are already
proved as standalone functions, so the inline is a transliteration of proven logic.

Then stage 2 step 4 (notes/proved-kernel.md): emit the set, point the runtime at it, delete EmitKanren/slangc,
confirm native and FlowRV agree.

## unify WIP (2026-12-14)

`KernelCore.lean` holds `unify1` (single-pair unify, vars + atoms, walk inlined), not yet in the lakefile build.
`unify1_wf` fails `decide`: a `bodyTy` seq/ite nesting issue in the inlined body. Pin it with the diagnostics
`#eval unify1.body.returns` and `#eval decide (bodyTy (params++locals) ret false unify1.body = true)`, likely a
nested `.ite _ _ .skip` sitting as a left `.seq` element (bodyTy wants `!s1.isSeq`). Then add pair recursion.
