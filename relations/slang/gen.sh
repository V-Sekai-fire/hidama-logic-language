#!/bin/bash
# SPDX-License-Identifier: Apache-2.0
# Emits the kanren kernel from the Lean generator and compiles it to C++ for the runtime (as the AVBD guest does).
set -e
cd "$(dirname "$0")"
SLANGC=${SLANGC:-slangc}
lake build emit_kanren
mkdir -p out
./.lake/build/bin/emit_kanren > out/kanren_unify.slang
"$SLANGC" out/kanren_unify.slang -target cpp -entry main -stage compute -o ../runtime/kanren_unify.cpp
# A portable prelude include (build with -I<slang>/include), and the repository's formatting.
sed -i 's|^#include ".*slang-cpp-prelude.h"|#include "slang-cpp-prelude.h"|' ../runtime/kanren_unify.cpp
if command -v "${CLANG_FORMAT:-clang-format}" >/dev/null; then "${CLANG_FORMAT:-clang-format}" -i ../runtime/kanren_unify.cpp; fi
if [ "${PLANT_OUT:-}" ]; then # the planted kernel, for tests/unify_differential.cpp's control
	./.lake/build/bin/emit_kanren --plant-no-undo > out/kanren_unify_plant.slang
	"$SLANGC" out/kanren_unify_plant.slang -target cpp -entry main -stage compute -o "$PLANT_OUT"
	sed -i 's|^#include ".*slang-cpp-prelude.h"|#include "slang-cpp-prelude.h"|' "$PLANT_OUT"
fi
