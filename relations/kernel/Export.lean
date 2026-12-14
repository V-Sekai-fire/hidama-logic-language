import KernelBits
/-! Writes `kernel_bits.{h,c}` (`Kernel.popcount`), printed by Trust-Lean's proved printer. No slangc.
    lake env lean --run Export.lean [out-dir]   (default .) -/
def main (args : List String) : IO Unit := do
  let dir := args.headD "."
  let (h, c) := TrustLean.emitFile "kernel_bits" "V-Sekai-fire/trust-lean 39a6c26" [Kernel.popcount, Kernel.amtIndex]
  IO.FS.writeFile (dir ++ "/kernel_bits.h") h
  IO.FS.writeFile (dir ++ "/kernel_bits.c") c
  IO.println s!"wrote {dir}/kernel_bits.h and kernel_bits.c"
