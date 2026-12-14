#!/usr/bin/env bash
# SPDX-License-Identifier: Apache-2.0
# measure.sh <build-dir>: the boxed cost of one scalar argument in a tabled call key, the signal that decides
# whether the type system's unboxing is worth a frontier round (notes/type-system.md). <build-dir> holds the
# binaries the fzn CI job builds: vsrel_to_json, vkrc, vkr_native. It compiles term_key.vsrel and
# scalar_key.vsrel (same three answers, the second threads one int through path's key), runs each under
# --stats, and prints heap_words for each and their difference. The difference is the ceiling on what holding
# that scalar unboxed could save; a small difference means the optimisation is not worth the soundness tax.
set -eu
B=$1
here=$(cd "$(dirname "$0")" && pwd)
w=$(mktemp -d)
trap 'rm -rf "$w"' EXIT
heap_of() {
	"$B/vsrel_to_json" "$here/$1" "$w/$1.json"
	"$B/vkrc" "$w/$1.json" "$w/$1.vkr"
	"$B/vkr_native" "$w/$1.vkr" --stats 2>&1 >/dev/null | sed -n 's/.*heap_words \([0-9]*\).*/\1/p'
}
term=$(heap_of term_key.vsrel)
scalar=$(heap_of scalar_key.vsrel)
printf 'term_key   heap_words %s\n' "$term"
printf 'scalar_key heap_words %s\n' "$scalar"
printf 'one scalar key argument costs %s words over three answers\n' "$((scalar - term))"
