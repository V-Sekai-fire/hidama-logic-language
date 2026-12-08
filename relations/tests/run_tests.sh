#!/usr/bin/env bash
# SPDX-License-Identifier: Apache-2.0
# run_tests.sh <build-dir>: every example from its canonical shrubbery source (examples/*.vsirel) through
# vsirel_to_json -> vkrc -> guest ELF -> FlowRV, compared with the native runtime, with the independent
# reference (tests/reference.py) and with the answers microKanren gives; the derived YAML-LD must read back
# as the same JSON; then the planted defects, each of which must change some output.
#
# <build-dir> holds: vsirel_to_json, yamlld_to_json, vkrc, vkr_native, vkr_flowrv, vkr_guest.elf, and the planted builds
# (compiled from the same sources with VKR_PLANT_NO_SWAP, VKRC_PLANT_UNTABLED and VKRC_PLANT_EMPTY_CHOICE_SUCCEEDS):
# vkr_native_noswap (mplus without its swap), vkrc_untabled (no relation tabled) and vkrc_noguard (an empty flow/choose succeeds, so a failed
# unification guard no longer fails).
set -u
B=$1
# Always test what the sources build now: a failed build is a failed test, never a stale binary.
"$(dirname "$0")/build.sh" "$B" "${FLOWRV_INCLUDE:?set FLOWRV_INCLUDE to hidama-flowrv/include}" "${RVGCC:?set RVGCC to a riscv64 gcc}" "${SLANG_INCLUDE:?set SLANG_INCLUDE to the Slang include directory}" || { echo "relations: the build failed"; exit 1; }
here=$(cd "$(dirname "$0")/.." && pwd); w=$(mktemp -d); fails=0
check() { if [ "$1" = ok ]; then echo "  ok: $2"; else echo "  FAIL: $2"; fails=$((fails + 1)); fi; }
for y in "$here"/examples/*.vsirel; do
	e=$(basename "$y" .vsirel)
	"$B/vsirel_to_json" "$y" "$w/$e.json" || { check bad "$e: the shrubbery source reads"; continue; }
	"$B/yamlld_to_json" --render "$w/$e.json" "$w/$e.yamlld" && "$B/yamlld_to_json" "$w/$e.yamlld" "$w/$e.back.json"
	check "$(python3 -c 'import json,sys; sys.exit(json.load(open(sys.argv[1])) != json.load(open(sys.argv[2])))' "$w/$e.json" "$w/$e.back.json" && echo ok)" "$e: the derived YAML-LD reads back as the same graph"
	"$B/vkrc" "$w/$e.json" "$w/$e.vkr" && "$B/vkrc" "$w/$e.json" "$B/vkr_guest.elf" "$w/$e.elf" || { check bad "$e: compiles"; continue; }
	"$B/vkr_flowrv" "$w/$e.elf" > "$w/$e.flowrv"; check "$([ $? = 0 ] && echo ok)" "$e: the guest exits cleanly on FlowRV"
	"$B/vkr_native" "$w/$e.vkr" > "$w/$e.native"
	python3 "$here/tests/reference.py" "$w/$e.json" > "$w/$e.ref"
	check "$(cmp -s "$w/$e.flowrv" "$w/$e.native" && echo ok)" "$e: FlowRV == native"
	check "$(cmp -s "$w/$e.flowrv" "$w/$e.ref" && echo ok)" "$e: FlowRV == the independent reference"
	# Degradation: a viewer with KHR_interactivity alone demotes this extension's operations to no-op nodes.
	"$B/vkrc" --khr-only "$w/$e.json" "$w/$e.khr.vkr" && "$B/vkr_native" "$w/$e.khr.vkr" > "$w/$e.khr" 2>&1
	check "$([ $? = 0 ] && echo ok)" "$e: runs cleanly with KHR_interactivity alone"
	if ! grep -q VSEKAI_interactivity_relations "$w/$e.json"; then
		check "$(cmp -s "$w/$e.khr" "$w/$e.native" && echo ok)" "$e: plain KHR_interactivity, with no trace of this extension"
	fi
	# The compatibility profile: graph 0 is a plain KHR fallback that logs the program's answers, and the
	# relational program, named by the extension, still runs as it did.
	if grep -q VSEKAI_interactivity_relations "$w/$e.json"; then
		"$B/vsirel_to_json" --bake "$w/$e.native" "$y" "$w/$e.profile.json" &&
			"$B/vkrc" --khr-only "$w/$e.profile.json" "$w/$e.fb.vkr" && "$B/vkr_native" "$w/$e.fb.vkr" > "$w/$e.fb" &&
			"$B/vkrc" "$w/$e.profile.json" "$w/$e.rel.vkr" && "$B/vkr_native" "$w/$e.rel.vkr" > "$w/$e.rel"
		{ grep -v '^--$' "$w/$e.native"; echo --; } > "$w/$e.fb.want"
		check "$(cmp -s "$w/$e.fb" "$w/$e.fb.want" && echo ok)" "$e: with KHR_interactivity alone, the profile's fallback logs the same answers"
		check "$(cmp -s "$w/$e.rel" "$w/$e.native" && echo ok)" "$e: with this extension, the profile's relational graph runs as before"
		check "$(python3 "$here/tests/reference.py" "$w/$e.profile.json" | cmp -s - "$w/$e.native" && echo ok)" "$e: the reference runs the profile's relational graph"
	fi
	if [ -f "$here/examples/$e.expected" ]; then check "$(cmp -s "$w/$e.flowrv" "$here/examples/$e.expected" && echo ok)" "$e: the answers microKanren gives"; fi
done
# Planted: each must change an output, or the gate above could not have caught it.
"$B/vkr_native_noswap" "$w/interleave.vkr" > "$w/noswap" 2>&1
check "$(cmp -s "$w/noswap" "$w/interleave.native" || echo ok)" "planted: mplus without its swap changes interleave"
"$B/vkrc_noguard" "$w/appendo.json" "$w/appendo_noguard.vkr" && "$B/vkr_native" "$w/appendo_noguard.vkr" > "$w/noguard"
check "$(cmp -s "$w/noguard" "$w/appendo.native" || echo ok)" "planted: an empty flow/choose that succeeds changes appendo"
"$B/vkrc_untabled" "$w/path_tabled.json" "$w/path_untabled.vkr" && "$B/vkr_native" "$w/path_untabled.vkr" > "$w/untabled" 2>&1
check "$(cmp -s "$w/untabled" "$w/path_tabled.native" || echo ok)" "planted: without tabling, the left-recursive path does not reach its fixpoint"
# The kernel's unify (Lean -> Slang -> C++) against microKanren's recursive unify, and its planted defect.
g++ -std=c++17 -O2 -w -I"$SLANG_INCLUDE" "$here/tests/unify_differential.cpp" -o "$w/unify_diff"
check "$("$w/unify_diff" > /dev/null && echo ok)" "the kernel's unify agrees with microKanren's unify"
check "$("$w/unify_diff" --plant > /dev/null || echo ok)" "planted: unify taking a pair's rest first changes the substitution"
# The differential search over random programs (relations/witness, built with `lake build` there), when built.
if [ -x "$here/witness/.lake/build/bin/relations_witness" ]; then
	check "$("$here/witness/.lake/build/bin/relations_witness" differential "$B" "$here/tests/reference.py" > "$w/witness" 2>&1 && echo ok)" "plausible-witness-dag finds no program where the pipelines differ"
fi
rm -rf "$w"
[ $fails = 0 ] && echo "relations: all checks passed" || { echo "relations: $fails failed"; exit 1; }
