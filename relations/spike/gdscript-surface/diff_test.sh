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
# The committed shrubbery.vsrel (std/shrubbery.vsrel converted by --to-gd, with its GDScript-reserved relation
# `class` renamed to char_class) compiles byte-identical to the shrubbery original, renamed the same way, with a
# lexer goal appended. A relation rename only changes its event-id label, so renaming both keeps the graph equal.
sed -E 's/\bclass\b/char_class/g' "$root/std/shrubbery.vsrel" > /tmp/_s.vsrel
printf '\nsolve (q):\n  char_class(65, q)\n' >> /tmp/_s.vsrel
cp "$here/shrubbery.vsrel" /tmp/_s.gds
printf '\nfunc solve(q):\n\tchar_class(65, q)\n' >> /tmp/_s.gds
"$B/vsrel_to_json" --gd /tmp/_s.gds /tmp/_sg.json && "$B/vsrel_to_json" /tmp/_s.vsrel /tmp/_ss.json &&
	cmp -s /tmp/_sg.json /tmp/_ss.json && echo "ok: shrubbery.vsrel == std/shrubbery.vsrel (class->char_class)" || { echo "FAIL: shrubbery"; exit 1; }

exit $((fails>0))
