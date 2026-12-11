#!/usr/bin/env python3
"""diagrams_page.py <dir> <sources> [<models>]: write <dir>/index.html, the page that shows every .lot that
vsrel_diagrams --all drew, each below the .vsrel program it was drawn from (<sources>/<name>.vsrel, or
<models>/*/<name>.vsrel; copied into <dir>).

Each diagram is a figure: the program's source; the diagram as a Deep Zoom image of the .lot's last frame
(<dir>/<name>.dzi, baked by lot_to_deepzoom.py) in OpenSeadragon, from jsDelivr, which loads a tile at a time and
zooms and pans by mouse, touch and keyboard; then the same as text, for a reader who cannot see it: the run (the
text alternative the .lot carries in meta.d: its final variables and glTF properties and its log) and the nodes
(<dir>/<name>.nodes.json from vsrel_diagrams: each node's configuration, inputs and outputs, linked along the
wires); and links to the .vsrel and the .lot (video/lottie+json), which holds the animated run.
"""
import html
import json
import re
import shutil
import sys
from pathlib import Path

OPENSEADRAGON = "https://cdn.jsdelivr.net/npm/openseadragon@6.1.1/build/openseadragon/openseadragon.min.js"
OSD_IMAGES = "https://cdn.jsdelivr.net/npm/openseadragon@6.1.1/build/openseadragon/images/"


def node_list(index, listing):
    """The drawn graph as text: an ordered list of nodes, each with its configuration, inputs and outputs, and links
    along its wires."""
    nodes = listing["nodes"]

    def ref(end):
        k = end["node"]
        return (f'<a href="#v{index}n{k}">node {k}, {html.escape(nodes[k]["op"])}</a>, '
                f'socket {html.escape(end["socket"])}')

    items = []
    for k, n in enumerate(nodes):
        rows = [f"configuration {html.escape(c)}" for c in n["config"]]
        for p in n["in"]:
            where = (" from " + " and ".join(ref(e) for e in p["from"]) if p["from"]
                     else f" = {html.escape(p['value'])}" if p["value"] else " unwired")
            rows.append(f"input {html.escape(p['name'])} ({html.escape(p['type'])}){where}")
        for p in n["out"]:
            where = " to " + " and ".join(ref(e) for e in p["to"]) if p["to"] else " unwired"
            rows.append(f"output {html.escape(p['name'])} ({html.escape(p['type'])}){where}")
        inner = "".join(f"<li>{r}</li>" for r in rows)
        items.append(f'<li id="v{index}n{k}">Node {k}: {html.escape(n["op"])}' + (f"<ul>{inner}</ul>" if inner else "") + "</li>")
    return f'<ol start="0">{"".join(items)}</ol>'


def figure(index, path, sources):
    data = json.loads(path.read_text(encoding="utf-8"))
    name = html.escape(path.name)
    found = [folder / (path.stem + ".vsrel") for folder in sources]
    program = next((p for p in found if p.is_file()), found[0])
    source_name = html.escape(program.name)
    source = html.escape(program.read_text(encoding="utf-8")) if program.is_file() else ""
    shutil.copyfile(program, path.parent / program.name) if program.is_file() else None
    description = html.escape(data.get("meta", {}).get("d", path.name))
    listing_path = path.with_suffix(".nodes.json")
    listing = json.loads(listing_path.read_text(encoding="utf-8")) if listing_path.is_file() else {"nodes": []}
    count = len(listing["nodes"])
    size = re.search(r'Width="(\d+)" Height="(\d+)"', path.with_suffix(".dzi").read_text(encoding="utf-8"))
    aspect = f"{size.group(1)} / {size.group(2)}" if size else "16 / 9"
    return f"""<figure aria-labelledby="cap{index}">
<figcaption id="cap{index}"><h2>{source_name}</h2> <a href="{source_name}" type="text/plain" download>Download {source_name}</a>
 <a href="{name}" type="video/lottie+json" download>Download {name} (video/lottie+json)</a></figcaption>
<div class="pair">
<section aria-labelledby="src{index}"><h3 id="src{index}">Source</h3><pre tabindex="0"><code>{source}</code></pre></section>
<section aria-labelledby="dia{index}"><h3 id="dia{index}">Diagram</h3>
<div class="viewer" id="v{index}" style="aspect-ratio:{aspect}" data-dzi="{html.escape(path.stem)}.dzi" role="img" aria-label="The diagram of {source_name}: the graph of {count} nodes and the end of its run. The run and the nodes follow as text."></div>
<details><summary>The run, as text</summary><p>{description}</p></details>
<details><summary>The {count} nodes, as text</summary>{node_list(index, listing)}</details>
</section>
</div>
</figure>"""


def main():
    if len(sys.argv) < 3:
        sys.exit("usage: diagrams_page.py <dir> <sources> [<models>]")
    folder = Path(sys.argv[1])
    sources = [Path(sys.argv[2])]
    if len(sys.argv) > 3:
        sources += sorted(p for p in Path(sys.argv[3]).iterdir() if p.is_dir())
    files = sorted(folder.glob("*.lot"))
    if not files:
        sys.exit(f"diagrams_page.py: no .lot files in {folder}")
    title = "vsrel_diagrams: the portable KHR_interactivity graphs of relations/examples"
    names = ",".join(json.dumps(f.name) for f in files)
    figures = "\n".join(figure(i, f, sources) for i, f in enumerate(files))
    page = f"""<!doctype html>
<html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>{title}</title>
<style>
body{{font:16px Helvetica,Arial,sans-serif;margin:16px;background:#eef1f6;color:#1c2430}}
figure{{background:#fff;border:1px solid #c7ceda;margin:16px 0;padding:12px}}
h2{{font-size:1.1rem;margin:0;display:inline}} h3{{font-size:1rem}}
.pair{{display:flex;flex-direction:column;gap:16px}}
pre{{margin:0;padding:12px;background:#12161d;color:#e6e9ef;border-radius:6px;overflow:auto;max-height:40rem;font:14px/1.5 ui-monospace,Menlo,Consolas,monospace}}
pre:focus-visible{{outline:3px solid #2c882c;outline-offset:2px}}
.viewer{{width:100%;max-height:80vh;min-height:16rem;background:#fff;border:1px solid #c7ceda}}
details{{margin:8px 0}} summary{{cursor:pointer}} summary:focus-visible{{outline:3px solid #2c882c;outline-offset:2px}}
button{{font:inherit;padding:6px 14px;border:2px solid #1c2430;border-radius:6px;background:#fff;color:#1c2430;cursor:pointer}}
button:focus-visible,a:focus-visible{{outline:3px solid #2c882c;outline-offset:2px}}
a{{color:#256f25}}
</style>
<main>
<h1>{title}</h1>
<p>Each figure shows a vsrel program above the diagram of its portable KHR_interactivity graph, at the end of its run from <code>event/onStart</code>. Zoom with the buttons, a double click, a pinch or the + and - keys, and drag or use the arrow keys to move. The run and the nodes follow each diagram as text. The .lot download holds the animated run.</p>
{figures}
</main>
<script src="{OPENSEADRAGON}"></script>
<script>
// Each diagram is a Deep Zoom image of its .lot's last frame, which OpenSeadragon loads a tile at a time.
document.querySelectorAll('.viewer').forEach((element) => {{
  OpenSeadragon({{element, tileSources: element.dataset.dzi, prefixUrl: '{OSD_IMAGES}', showNavigator: true,
    navigatorPosition: 'TOP_RIGHT', visibilityRatio: 0.5, maxZoomPixelRatio: 2,
    gestureSettingsMouse: {{scrollToZoom: false}}}});
}});
</script>
</html>
"""
    (folder / "index.html").write_text(page, encoding="utf-8")
    print(f"wrote {folder / 'index.html'} ({len(files)} diagrams)", file=sys.stderr)


if __name__ == "__main__":
    main()
