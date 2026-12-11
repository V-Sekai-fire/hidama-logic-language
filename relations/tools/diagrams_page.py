#!/usr/bin/env python3
"""diagrams_page.py <dir> <sources>: write <dir>/index.html, the page that shows every .lot that vsrel_diagrams --all
drew, each below the .vsrel program it was drawn from (<sources>/<name>.vsrel, copied into <dir>).

Each diagram is a figure: the program's source, an image (role="img") labelled with the text alternative the .lot
carries in meta.d (which also gives the run's final variable values and its log), a button that pauses and plays
it, and links to the .vsrel and the .lot (video/lottie+json). The run's Variables and Log are panels inside the
diagram. A diagram plays its run once where the viewer sees it (WCAG 2.2.2): it starts from its first
frame when at least half of it is on screen, pauses when it leaves the screen and goes on when it comes back, and
stops on its last frame. A pause from its button holds until its button plays it. With reduced motion set, a diagram
shows its last frame until its button replays it. The page plays each .lot with ThorVG's lottie-player (WebAssembly),
from jsDelivr; the .lot embeds its fonts, so every renderer draws the same glyphs.

A program found in <models>/<name>/ (relations/models: a glTF model and a vsrel program for it) also gets a player:
the KHR_interactivity authoring tool's viewer (view=scene, without its graph editor) in a frame, running
<dir>/<name>/*.gltf, which is the model with the program's graph in it (model_with_program.py).
"""
import html
import json
import re
import shutil
import sys
from pathlib import Path

THORVG_PLAYER = "https://cdn.jsdelivr.net/npm/@thorvg/lottie-player@1.1.4/dist/lottie-player.js"


def figure(index, path, sources):
    data = json.loads(path.read_text(encoding="utf-8"))
    name = html.escape(path.name)
    found = [folder / (path.stem + ".vsrel") for folder in sources]
    program = next((p for p in found if p.is_file()), found[0])
    source_name = html.escape(program.name)
    source = html.escape(program.read_text(encoding="utf-8")) if program.is_file() else ""
    shutil.copyfile(program, path.parent / program.name) if program.is_file() else None
    description = html.escape(data.get("meta", {}).get("d", path.name))
    # A program of a glTF model (models/<name>/) plays in the authoring tool's viewer, from the model the site
    # carries with the program's graph in it (<dir>/<name>/).
    models = sorted((path.parent / program.parent.name).glob("*.gltf")) if program.parent.parent.name == "models" else []
    player = ""
    if models:
        model = f"{program.parent.name}/{models[0].name}"
        player = f"""
<section aria-labelledby="ply{index}"><h3 id="ply{index}">Player</h3>
<p>The KHR_interactivity authoring tool's viewer runs <a href="{html.escape(model)}" download>{html.escape(models[0].name)}</a>, the model with this program's graph. Select a key. <a class="khr-open" data-model="{html.escape(model)}" href="{AUTHORING_TOOL}">Open it in the authoring tool</a>.</p>
<iframe class="khr-player" data-model="{html.escape(model)}" title="{html.escape(models[0].name)} in the KHR_interactivity authoring tool's viewer" loading="lazy" allow="fullscreen; xr-spatial-tracking"></iframe>
</section>"""
    return f"""<figure aria-labelledby="cap{index}">
<figcaption id="cap{index}"><h2>{source_name}</h2> <a href="{source_name}" type="text/plain" download>Download {source_name}</a>
 <a href="{name}" type="video/lottie+json" download>Download {name} (video/lottie+json)</a></figcaption>
<div class="pair">
<section aria-labelledby="src{index}"><h3 id="src{index}">Source</h3><pre tabindex="0"><code>{source}</code></pre></section>
<section aria-labelledby="dia{index}"><h3 id="dia{index}">Diagram</h3><div class="anim" id="a{index}" role="img" aria-label="{description}"></div></section>{player}
</div>
<p><button type="button" id="b{index}" aria-controls="a{index}">Play</button> <span id="m{index}" aria-live="polite"></span></p>
</figure>"""


AUTHORING_TOOL = "https://github.khronos.org/glTF-InteractivityGraph-AuthoringTool/"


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
.anim{{width:100%}}
iframe{{width:100%;height:48rem;border:1px solid #c7ceda}}
button{{font:inherit;padding:6px 14px;border:2px solid #1c2430;border-radius:6px;background:#fff;color:#1c2430;cursor:pointer}}
button:focus-visible,a:focus-visible{{outline:3px solid #2c882c;outline-offset:2px}}
a{{color:#256f25}}
</style>
<main>
<h1>{title}</h1>
<p>Each figure shows a vsrel program above the diagram of its portable KHR_interactivity graph, which runs from <code>event/onStart</code>. A diagram plays its run once when it comes into view and stops on its last frame. Its button pauses, plays or replays it. With reduced motion set, a diagram shows its last frame until you replay it.</p>
{figures}
</main>
<script src="{THORVG_PLAYER}"></script>
<script>
// Each player opens the authoring tool's viewer (view=scene, no graph editor) on its model, by absolute URL.
document.querySelectorAll('[data-model]').forEach((e) => {{
  const tool = '{AUTHORING_TOOL}?view=scene&engine=babylon&model=' + encodeURIComponent(new URL(e.dataset.model, location.href).href);
  if (e.tagName === 'IFRAME') e.src = tool; else e.href = tool;
}});
const reduce = window.matchMedia('(prefers-reduced-motion: reduce)').matches;
[{names}].forEach(async (n, i) => {{
  const m = document.getElementById('m' + i), btn = document.getElementById('b' + i), box = document.getElementById('a' + i);
  try {{
    const d = await (await fetch(n)).json();
    const last = d.op - d.ip - 1;
    const a = document.createElement('lottie-player');
    a.style.display = 'block';
    a.style.width = '100%';
    a.style.aspectRatio = d.w + ' / ' + d.h;
    box.appendChild(a);
    // A plain button whose label is its action (no aria-pressed): Pause while playing, Play when paused partway,
    // Replay when the run has ended.
    let held = reduce, started = false, ended = reduce, visible = false, playing = false;
    const show = () => {{ btn.textContent = playing ? 'Pause' : ended ? 'Replay' : 'Play'; }};
    const run = (from_start) => {{ if (from_start) a.seek(0); a.play(); playing = true; started = true; ended = false; show(); }};
    const stop = () => {{ a.pause(); playing = false; show(); }};
    a.addEventListener('load', () => {{
      a.seek(reduce ? last : 0);
      new IntersectionObserver((entries) => {{
        visible = entries[0].isIntersecting;
        if (visible && !held && !ended) run(!started);
        else if (!visible && playing) stop();
      }}, {{threshold: 0.5}}).observe(box);
    }});
    a.addEventListener('complete', () => {{ playing = false; ended = true; a.seek(last); show(); }});
    a.addEventListener('error', () => {{ m.textContent = 'Could not draw ' + n; }});
    btn.addEventListener('click', () => {{
      if (playing) {{ held = true; stop(); }}
      else {{ held = false; run(ended || !started); }}
    }});
    show();
    await customElements.whenDefined('lottie-player');
    await a.load(JSON.stringify(d));
  }} catch (e) {{ m.textContent = 'Could not load ' + n + ': ' + e.message; }}
}});
</script>
</html>
"""
    (folder / "index.html").write_text(page, encoding="utf-8")
    print(f"wrote {folder / 'index.html'} ({len(files)} diagrams)", file=sys.stderr)


if __name__ == "__main__":
    main()
