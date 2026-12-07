#!/usr/bin/env bash
# Emit the relation kernels from Lean, compile them to SPIR-V, build the Vulkan gate and run it.
# Every tool comes from nixpkgs, so the loader, Mesa and the gate share one glibc.
#   gpu/build.sh [icd]   icd: lvp (lavapipe, CPU; the default, as in CI) or dzn (WSL's D3D12 GPUs)
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
icd=${1:-lvp}
store() { nix build "nixpkgs#$1" --print-out-paths --no-link | head -1; }
slang=$(store shader-slang); headers=$(store vulkan-headers); loader=$(store vulkan-loader); mesa=$(store mesa)
(cd "$here/lean" && lake build emit_kernels >/dev/null)
mkdir -p "$here/build"
for kernel in expand expand_planted; do
	"$here/lean/.lake/build/bin/emit_kernels" "$kernel" > "$here/kernels/$kernel.slang"
	"$slang/bin/slangc" "$here/kernels/$kernel.slang" -target spirv -profile spirv_1_3 -stage compute -entry main \
		-o "$here/build/$kernel.spv"
done
git -C "$here" diff --exit-code -- kernels/ # the committed kernels are what Lean emits
nix shell nixpkgs#gcc -c g++ -std=c++20 -O2 -I"$headers/include" "$here/host/closure_gate.cpp" \
	-L"$loader/lib" -lvulkan -Wl,-rpath,"$loader/lib" -o "$here/build/closure_gate"
LD_LIBRARY_PATH=/usr/lib/wsl/lib VK_LOADER_LAYERS_DISABLE='*' \
	VK_ICD_FILENAMES="$mesa/share/vulkan/icd.d/${icd}_icd.x86_64.json" "$here/build/closure_gate" "$here/build"
