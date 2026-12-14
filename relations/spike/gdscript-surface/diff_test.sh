#!/usr/bin/env bash
# SPDX-License-Identifier: Apache-2.0
# diff_test.sh <build-dir>: the GDScript-surface reader's differential test. Each <name>.gd here is a
# transliteration of an examples/<name>.vsrel; compiled with --gd it must give the byte-identical graph the
# shrubbery source gives, proving the new front-end lowers to the same proven core (translator, vkrc, kernel).
set -u
B=$1; here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../.." && pwd); fails=0
check() { # <name.gd> <name.vsrel>
	"$B/vsrel_to_json" --gd "$here/$1" /tmp/_gd.json && "$B/vsrel_to_json" "$root/$2" /tmp/_sh.json &&
		cmp -s /tmp/_gd.json /tmp/_sh.json && echo "ok: $1 == $2" || { echo "FAIL: $1 != $2"; fails=$((fails+1)); }
}
check concat.vsrel examples/concat.vsrel
check interleave.vsrel examples/interleave.vsrel
# classify.vsrel (new surface) vs classify.shrub.vsrel (old surface) — same graph, exercising math/eq, #symbol, pair, list
"$B/vsrel_to_json" --gd "$here/classify.vsrel" /tmp/_gd.json && "$B/vsrel_to_json" "$here/classify.shrub.vsrel" /tmp/_sh.json &&
	cmp -s /tmp/_gd.json /tmp/_sh.json && echo "ok: classify.vsrel == classify.shrub.vsrel" || { echo "FAIL: classify"; exit 1; }
exit $((fails>0))
