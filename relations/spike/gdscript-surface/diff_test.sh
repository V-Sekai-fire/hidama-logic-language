#!/usr/bin/env bash
# SPDX-License-Identifier: Apache-2.0
# diff_test.sh <build-dir>: the GDScript-surface reader's differential test. Each <name>.gd here is a
# transliteration of an examples/<name>.gdrel; compiled with --gd it must give the byte-identical graph the
# shrubbery source gives, proving the new front-end lowers to the same proven core (translator, vkrc, kernel).
set -u
B=$1; here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../.." && pwd); fails=0
check() { # <name.gd> <name.gdrel>
	"$B/gdrel_to_json" --gd "$here/$1" /tmp/_gd.json && "$B/gdrel_to_json" "$root/$2" /tmp/_sh.json &&
		cmp -s /tmp/_gd.json /tmp/_sh.json && echo "ok: $1 == $2" || { echo "FAIL: $1 != $2"; fails=$((fails+1)); }
}
check concat.gdrel examples/concat.gdrel
check interleave.gdrel examples/interleave.gdrel
# classify.gdrel (new surface) vs classify.shrub.gdrel (old surface) — same graph, exercising math/eq, #symbol, pair, list
"$B/gdrel_to_json" --gd "$here/classify.gdrel" /tmp/_gd.json && "$B/gdrel_to_json" "$here/classify.shrub.gdrel" /tmp/_sh.json &&
	cmp -s /tmp/_gd.json /tmp/_sh.json && echo "ok: classify.gdrel == classify.shrub.gdrel" || { echo "FAIL: classify"; exit 1; }
# The committed shrubbery.gdrel (std/shrubbery.gdrel converted by --to-gd, with its GDScript-reserved relation
# `class` renamed to char_class) compiles byte-identical to the shrubbery original, renamed the same way, with a
# lexer goal appended. A relation rename only changes its event-id label, so renaming both keeps the graph equal.
sed -E 's/\bclass\b/char_class/g' "$root/std/shrubbery.gdrel" > /tmp/_s.gdrel
printf '\nsolve (q):\n  char_class(65, q)\n' >> /tmp/_s.gdrel
cp "$here/shrubbery.gdrel" /tmp/_s.gds
printf '\nfunc solve(q):\n\tchar_class(65, q)\n' >> /tmp/_s.gds
"$B/gdrel_to_json" --gd /tmp/_s.gds /tmp/_sg.json && "$B/gdrel_to_json" /tmp/_s.gdrel /tmp/_ss.json &&
	cmp -s /tmp/_sg.json /tmp/_ss.json && echo "ok: shrubbery.gdrel == std/shrubbery.gdrel (class->char_class)" || { echo "FAIL: shrubbery"; exit 1; }

# Flow-layer round-trip: each example emitted to valid GDScript by --to-gd and read back by --gd gives the same
# graph (hello/khr_state/khr_loops/khr_bitwise/khr_switch_loop are the flow layer; the rest are relational).
for name in hello khr_state khr_loops khr_bitwise khr_switch_loop khr_long_loop fives_sixes concat interleave path_tabled; do
	"$B/gdrel_to_json" --to-gd "$root/examples/$name.gdrel" /tmp/_f.gd &&
		"$B/gdrel_to_json" --gd /tmp/_f.gd /tmp/_frt.json &&
		"$B/gdrel_to_json" "$root/examples/$name.gdrel" /tmp/_fo.json &&
		cmp -s /tmp/_frt.json /tmp/_fo.json && echo "ok: $name --to-gd|--gd round-trips" || { echo "FAIL: $name round-trip"; exit 1; }
done

"$B/gdrel_to_json" --to-gd "$root/models/calculator/calculator.gdrel" /tmp/_c.gd &&
	"$B/gdrel_to_json" --gd /tmp/_c.gd /tmp/_crt.json &&
	"$B/gdrel_to_json" "$root/models/calculator/calculator.gdrel" /tmp/_co.json &&
	cmp -s /tmp/_crt.json /tmp/_co.json && echo "ok: calculator --to-gd|--gd round-trips" || { echo "FAIL: calculator"; exit 1; }

exit $((fails>0))
