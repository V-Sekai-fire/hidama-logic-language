import KernelBits
import KernelTerm
import KernelWalk
import KernelUnify
import KernelSolve
import KernelCore
/-! Writes the proved MicroC kernel C (popcount, and the tagged-term accessors), printed by Trust-Lean's proved
    printer -- no slangc. lake env lean --run Export.lean [out-dir] -/
def main (args : List String) : IO Unit := do
  let dir := args.headD "."
  let funcs := [Kernel.popcount, KernelTerm.tagFn, KernelTerm.payloadFn, KernelTerm.encVarFn, KernelTerm.encAtomFn, KernelWalk.walk1, KernelWalk.walk, KernelUnify.ext, KernelUnify.encPairFn, KernelUnify.carFn, KernelUnify.cdrFn, KernelUnify.occurs, KernelCore.unify1, KernelSolve.freshFn, KernelSolve.solve]
  let (h, c) := TrustLean.emitFile "kernel" "V-Sekai-fire/trust-lean 39a6c26" funcs
  IO.FS.writeFile (dir ++ "/kernel.h") h
  IO.FS.writeFile (dir ++ "/kernel.c") c
  IO.println s!"wrote {dir}/kernel.h and kernel.c ({funcs.length} funcs)"
