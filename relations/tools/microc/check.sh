#!/usr/bin/env bash
# MicroC <-> gdrel (microc.gdrel): example.gdrel against example.expected, then a planted relation (sub mapped to
# add) that must not match. Usage: check.sh <dir with gdrel_to_json, vkrc and vkr_native>. Exits 1 on any miss.
set -eu
B=$1; D=$(cd "$(dirname "$0")" && pwd); W=$(mktemp -d); fail=0
run() { cat "$1" "$D/example.gdrel" >"$W/p.gdrel"
	if ! "$B/gdrel_to_json" "$W/p.gdrel" "$W/p.json" >"$W/err" 2>&1 || ! "$B/vkrc" "$W/p.json" "$W/p.vkr" >>"$W/err" 2>&1; then
		echo error; return; fi
	"$B/vkr_native" "$W/p.vkr"; }
if [ "$(run "$D/microc.gdrel")" = "$(cat "$D/example.expected")" ]; then echo "ok   example: forwards and backwards"
else echo "FAIL example: differs from example.expected"; fail=1; fi
sed "/  | op == #'sub/{n;s/name == #'sub/name == #'add/}" "$D/microc.gdrel" >"$W/planted.gdrel"
if grep -q "name == #'add" <(sed -n "/op == #'sub/{n;p}" "$W/planted.gdrel") && [ "$(run "$W/planted.gdrel")" != "$(cat "$D/example.expected")" ]; then
	echo "ok   planted: sub mapped to add is caught"
else echo "FAIL planted: the wrong relation matched (or was not planted)"; fail=1; fi
exit $fail
