#!/usr/bin/env bash
# SPDX-License-Identifier: Apache-2.0
# fetch_extension_api.sh [version]: the authoritative Godot type/API dump the gdrel surface maps onto, fetched
# the godot-sandbox way -- `godot --headless --dump-extension-api`. One dump covers both precisions: its
# builtin_class_sizes carries four build_configuration entries (float_32, float_64, double_32, double_64), so a
# single-precision binary's dump still lists the double-precision sizes. Writes extension_api.json to the CWD.
#
# Used to validate compiler/gdrel.cpp's KHR<->GDScript type map (see notes/gdscript-types.md): the surface types
# float2/3/4 -> Vector2/3/4, float3x3 -> Basis, float4x4 -> Projection (a true 4x4; Transform3D is 3x4), ref ->
# RefCounted; float2x2 has no Godot 2x2 type and stays untyped.
set -eu
V="${1:-4.8-stable}"
url="https://github.com/godotengine/godot/releases/download/${V}/Godot_v${V}_linux.x86_64.zip"
tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT
curl -sSfL "$url" -o "$tmp/godot.zip"
unzip -oq "$tmp/godot.zip" -d "$tmp"
bin=$(ls "$tmp"/Godot_v*_linux.x86_64); chmod +x "$bin"
( cd "$(pwd)" && "$bin" --headless --dump-extension-api )
echo "wrote extension_api.json for $("$bin" --version 2>/dev/null | head -1)"
