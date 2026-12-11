#!/usr/bin/env python3
"""same_behavior.py <vsrel_diagrams> <model.gltf> <program.vsrel> [count]: check that a vsrel program behaves as the
KHR_interactivity graph a glTF model carries. Both runs start, then select the same random sequence of the model's
selectable nodes (KHR_node_selectability), count sequences of 1 to 14 selections (default 100, seeded, so every run
checks the same ones), each 0.02 to 1 s after the one before, so some come while an earlier selection's delays run. Each run ends with the glTF properties it wrote, which vsrel_diagrams lists in the drawing's
text alternative; the program reads the model's own properties (--model). The runs must end with the same values
for every property either one wrote. Exits 1 on the first sequence where they differ.
"""
import json
import random
import re
import subprocess
import sys
import tempfile
from pathlib import Path


def written(tool, args):
    with tempfile.TemporaryDirectory() as folder:
        out = Path(folder) / "run.lot"
        subprocess.run([tool, *args, str(out)], check=True, capture_output=True)
        text = json.loads(out.read_text(encoding="utf-8"))["meta"]["d"]
    return dict(re.findall(r"(/(?:nodes|materials)/[^ ]+) = (\([^)]*\)|[^,.]+)", text))


def main():
    if len(sys.argv) not in (4, 5):
        sys.exit("usage: same_behavior.py <vsrel_diagrams> <model.gltf> <program.vsrel> [count]")
    tool, model, program = sys.argv[1:4]
    count = int(sys.argv[4]) if len(sys.argv) == 5 else 100
    nodes = json.loads(Path(model).read_text(encoding="utf-8"))["nodes"]
    selectable = [i for i, n in enumerate(nodes)
                  if n.get("extensions", {}).get("KHR_node_selectability", {}).get("selectable")]
    if not selectable:
        sys.exit(f"same_behavior.py: {model} has no selectable nodes")
    rng = random.Random(7)
    for k in range(count):
        # Each selection comes 0.02 to 1 s after the one before, so some come while an earlier one's delays run.
        at = 0.0
        times = []
        for _ in range(rng.randint(1, 14)):
            at += rng.choice((0.02, 0.05, 0.08, 0.3, 1.0))
            times.append(f"{rng.choice(selectable)}@{at:.2f}")
        picks = ",".join(times)
        theirs = written(tool, ["--select", picks, model])
        ours = written(tool, ["--model", model, "--select", picks, program])
        if theirs != ours:
            for path in sorted(set(theirs) | set(ours)):
                if theirs.get(path) != ours.get(path):
                    print(f"{path}: the model's graph {theirs.get(path)}, the program {ours.get(path)}", file=sys.stderr)
            sys.exit(f"same_behavior.py: selecting {picks} ends differently")
    print(f"{program} behaves as {model} on {count} sequences of selections of its {len(selectable)} selectable nodes",
          file=sys.stderr)


if __name__ == "__main__":
    main()
