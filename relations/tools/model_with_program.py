#!/usr/bin/env python3
"""model_with_program.py <model.gltf> <program.json> <out.gltf>: the glTF model with the KHR_interactivity graphs of a
compiled vsrel program (vsrel_to_json's output) in place of its own. The model keeps everything else; extensionsUsed
gains the program's extensions. The model's buffers stay where its URIs point, so copy them beside <out.gltf>.
"""
import json
import sys
from pathlib import Path


def main():
    if len(sys.argv) != 4:
        sys.exit("usage: model_with_program.py <model.gltf> <program.json> <out.gltf>")
    model = json.loads(Path(sys.argv[1]).read_text(encoding="utf-8"))
    program = json.loads(Path(sys.argv[2]).read_text(encoding="utf-8"))
    model.setdefault("extensions", {})["KHR_interactivity"] = program["extensions"]["KHR_interactivity"]
    used = model.setdefault("extensionsUsed", [])
    used += [e for e in program.get("extensionsUsed", []) if e not in used]
    Path(sys.argv[3]).write_text(json.dumps(model, separators=(",", ":")), encoding="utf-8")


if __name__ == "__main__":
    main()
