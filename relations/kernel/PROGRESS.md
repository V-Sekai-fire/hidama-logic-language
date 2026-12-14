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

`bxor` is native (`MicroCBinOp.bxor`). 64-bit ints and floats are two u32 words, unified by bitwise word-compare
(Search.lean unify: `H(u+2)!=H(w+2) || H(u+3)!=H(w+3)`), so no wide or float types are needed; `CType.isScalar32`
is `u32|bool` only, so a kernel function cannot even declare one. All u32 + word-indexed buffers, so FlowRV (RISC-V)
and native agree.

## Next: occurs, then unify

`occurs` (Search.lean `occursF`) and `unify` (`unifyF`) are a step up and need new scaffolding:

- **Cross-function calls.** `occurs` and `unify` call `walk` (and `unify` calls `ext`/`occurs`). The functions so
  far are self-contained and proved with `evalFunc_u32`; calls need the with-calls evaluator
  (`TrustLean.MicroC.CallEval`, `evalMicroC_withCalls`) and a function environment. Switch the proof idiom to that.
- **Two buffers + a heap term layout.** `occurs` uses its own stack `OC` and the term heap `H`, where a pair is
  `[tag, var, car, cdr]` at `H[t..t+3]`. unify uses the term stack `S`. The MicroC functions take these as extra
  `ptrU32` params; the concrete proofs build small heaps.
- **Shape:** `occurs(vid, t0, s, OC, H)` loops a stack; `unify(u0, v0, s, S, H)` loops, calling walk/ext/occurs.
  Prove behaviour on concrete terms (var occurs / does not; two atoms unify or not; a var binds; a pair recurses),
  the same `decide`-through-the-evaluator style, under the with-calls evaluator.

Then stage 2 step 4 (notes/proved-kernel.md): emit the whole set, point the runtime at it, delete
`EmitKanren`/`slangc`, and confirm the native and FlowRV runtimes still agree.
