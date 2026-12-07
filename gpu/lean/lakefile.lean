import Lake
open Lake DSL

package RelationKernels where

require LeanSlang from git
  "https://github.com/V-Sekai-fire/lean-slang.git" @ "v0.0.5"

lean_lib RelationKernels where

@[default_target] lean_exe emit_kernels where
  root := `EmitKernels
