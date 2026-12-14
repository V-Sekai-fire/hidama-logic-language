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

## No MicroC extension: emulate `^` and `popcount`, proved

The kernel uses `& | << >> ^ countbits`. MicroC has `& | << >>`, arith and compare. The two missing ops are not
added natively; they are emulated over the existing ops and proved `bv_decide`-style, exactly like Morton's
`spread`/`gather`:

- `bxor` needs nothing: `MicroCBinOp.bxor` is already a native, proved op.
- `popcount`: the SWAR sequence (`v -= (v>>1)&0x55555555; v=(v&0x33..)+((v>>2)&0x33..); v=(v+(v>>4))&0x0f..;
  v+=v>>8; v+=v>>16; v&0x3f`) over `band`/`bshr`/`sub`/`add`, branchless. Done and proved in the Garrison entry
  (`server/lean/GarrisonBits.lean`): `popcount_spec` shows the MicroC function computes the Lean `popcnt` by `rfl`,
  and `popcnt_is_bitcount` proves `popcnt` equals the true set-bit count by `bv_decide`. Note: the bit-count
  reference must be an explicit 32-term sum, not a `List.foldl`/`UInt32.ofNat` fold, or `bv_decide` abstracts the
  fold and reports a spurious counterexample.

Emulation beats native ops here: the proved printer, semantics and `_correct` lemmas stay untouched (the trusted
base does not grow), each identity is decided by `bv_decide` over 32 bits (no hand proof), and the C is portable
(no hardware `POPCNT`). Native ops would buy only a single-instruction popcount on the AMT index path, which SWAR
already handles branchlessly, at the cost of a larger proved printer. So the kernel moves onto the existing proved
printer with no MicroC change at all.

## Stages (each a standalone win; soundness is the default gate, completeness optional)

1. Emulate `bxor` and `popcount` as proved MicroC sequences over existing ops (`bv_decide`, no printer change). Routine.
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
