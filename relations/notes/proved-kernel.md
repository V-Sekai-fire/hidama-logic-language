# A proved kernel, without slangc

Today the kernel (`slang/KanrenSlang/Search.lean`) is emitted to C through LeanSlang → Slang → `slangc`
(`slang/EmitKanren.lean`). `slangc` is a large, unproved compiler in the trusted base. vsrel's trust is empirical —
two runtimes (`vkr_native`, FlowRV) agree, the vsrel-written reader matches the C++ reader, and the FZN answers
match Gecode — not a proof (the kernel carries no theorems). The goal: make the default trust a Lean proof, and
make the oracle checks (Gecode, dual-runtime) an optional extra lane, not the basis of trust.

## Why this is tractable

The kernel is already recursion-free: its own header says it is "an interpreter over bytecode written over int
buffers, since Slang has no recursion." It carries its own stacks (`MP`, `OC`, `B`, `RS`) and loops with
`whileLoop`. That flat int-buffer stack-machine is exactly what Trust-Lean MicroC already expresses and proves:
`server/lean` (in the Garrison entry) emits `scanRun` — a `while` loop with `load`/`store` over `ptrU32` buffers,
`if`, assignment, arithmetic, compare and the bitwise `&` `|` `<<` `>>` — through the proved printer `emitFile`,
with `_spec`/`_wf`/`_roundtrip` theorems and `evalFunc_u32_correct`.

So the kernel can be re-expressed as MicroC functions over its heap buffer and emitted by the proved printer, with
`slangc` and Slang removed from the trusted base.

## The one gap: two MicroC ops

The kernel uses `& | << >> ^ countbits`. MicroC has `& | << >>` and the rest; it is missing exactly:

- `bxor` (`^`)
- `popcount` (`countbits`), for the array-mapped tries (no hashing in the indexes).

Each is a small addition: the op in the MicroC AST, the printer, the `evalFunc` semantics, and the `_correct`
lemma relating the semantics to `UInt32`. No new control flow or memory model is needed.

## Stages (each a standalone win; soundness is the default gate, completeness optional)

1. Add `bxor` and `popcount` to MicroC (printer + semantics + `_correct`). Routine.
2. Port `Search.lean`'s engine to MicroC functions over the heap buffer; emit with `emitFile`; delete
   `EmitKanren`/`slangc` from the pipeline. The generated C is then proved-printer output, CI diff-gated.
3. Prove unification is a most-general unifier (sound, complete, terminating). Routine.
4. Prove the goal algebra: `conj`/`disj`/`fresh` denote intersection/interleaving-union/exists; the search stream
   is sound (every answer satisfies the goal). Moderate.
5. Prove tabling sound (never a wrong answer). The default gate is **soundness** through here.
6. Completeness (fair interleaving; tabling misses nothing) stays guarded by the optional Gecode/dual-runtime lane,
   opt-in, not the default — it is the research-grade part.

Trusted base after stages 1-5: Lean, the MicroC printer and semantics proofs, and the C compiler (gcc; CompCert
would shrink the last link). Not `slangc`, not Slang, not an external solver.
