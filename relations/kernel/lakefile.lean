import Lake
open Lake DSL

-- The microKanren kernel's MicroC functions: specified and proved in Lean, emitted as C through Trust-Lean's
-- proved printer (no slangc). Stage 1 of notes/proved-kernel.md: popcount proved here; the VM primitives follow.
package «kanren-microc» where

require TrustLean from git
  "https://github.com/V-Sekai-fire/trust-lean.git" @ "39a6c2672d2b32ad3acce34b3126ab6593d3cc93"

@[default_target]
lean_lib «Kernel» where
  roots := #[`KernelBits, `KernelTerm, `KernelWalk, `KernelUnify, `KernelCore]
