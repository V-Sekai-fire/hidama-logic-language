#!/usr/bin/env python3
"""diagrams_page.py <dir> <sources>: write <dir>/index.html, the page that shows every .lot that vsrel_diagrams --all
drew, each below the .vsrel program it was drawn from (<sources>/<name>.vsrel, copied into <dir>).

Each diagram is a figure: the program's source, an image (role="img") labelled with the text alternative the .lot
carries in meta.d (which also gives the run's final variable values and its log), a button that pauses and plays
it, and links to the .vsrel and the .lot (video/lottie+json). The run's Variables and Log are panels inside the
diagram. A diagram plays its run once where the viewer sees it (WCAG 2.2.2): it starts from its first
frame when at least half of it is on screen, pauses when it leaves the screen and goes on when it comes back, and
stops on its last frame. A pause from its button holds until its button plays it. With reduced motion set, a diagram
shows its last frame until its button replays it. The page loads lottie-web from cdnjs.

When <dir>/calculator holds Needle's Calculator sample (relations/models/calculator), the page ends with it: the
KHR_interactivity authoring tool's player runs it from the site in a frame.
"""
import html
import json
import re
import shutil
import sys
from pathlib import Path

LOTTIE_WEB = "https://cdnjs.cloudflare.com/ajax/libs/bodymovin/5.12.2/lottie.min.js"


def figure(index, path, sources):
    data = json.loads(path.read_text(encoding="utf-8"))
    name = html.escape(path.name)
    program = sources / (path.stem + ".vsrel")
    source_name = html.escape(program.name)
    source = html.escape(program.read_text(encoding="utf-8")) if program.is_file() else ""
    shutil.copyfile(program, path.parent / program.name) if program.is_file() else None
    description = html.escape(data.get("meta", {}).get("d", path.name))
    return f"""<figure aria-labelledby="cap{index}">
<figcaption id="cap{index}"><h2>{source_name}</h2> <a href="{source_name}" type="text/plain" download>Download {source_name}</a>
 <a href="{name}" type="video/lottie+json" download>Download {name} (video/lottie+json)</a></figcaption>
<div class="pair">
<section aria-labelledby="src{index}"><h3 id="src{index}">Source</h3><pre tabindex="0"><code>{source}</code></pre></section>
<section aria-labelledby="dia{index}"><h3 id="dia{index}">Diagram</h3><div class="anim" id="a{index}" role="img" aria-label="{description}"></div></section>
</div>
<p><button type="button" id="b{index}" aria-controls="a{index}">Play</button> <span id="m{index}" aria-live="polite"></span></p>
</figure>"""


AUTHORING_TOOL = "https://github.khronos.org/glTF-InteractivityGraph-AuthoringTool/"


def calculator(folder):
    """The Calculator sample, when the site carries it: one entry per player that runs it."""
    if not (folder / "calculator" / "Calculator.gltf").exists():
        return ""
    return f"""<figure aria-labelledby="calc">
<figcaption><h2 id="calc">Calculator</h2> <a href="calculator/Calculator.gltf" download>Download Calculator.gltf</a>
 <a href="calculator/Calculator.bin" download>Download Calculator.bin</a></figcaption>
<p>Needle's Calculator glTF sample (<a href="https://github.com/needle-tools/glTF-Test-Assets-Interactivity/tree/main/Models/Calculator">needle-tools/glTF-Test-Assets-Interactivity</a>, licensed <a href="https://creativecommons.org/licenses/by/4.0/">CC BY 4.0</a>). Its KHR_interactivity graph has 639 nodes. Selecting a key runs the graph, which presses the key and writes the display.</p>
<section aria-labelledby="calc-khr"><h3 id="calc-khr">KHR_interactivity authoring tool</h3>
<p>The Khronos authoring tool's own player, with its Babylon engine, runs the model from this site. <a id="calc-khr-open" href="{AUTHORING_TOOL}">Open the Calculator in the authoring tool</a>.</p>
<iframe id="calc-khr-frame" title="Calculator in the KHR_interactivity authoring tool" loading="lazy" allow="fullscreen; xr-spatial-tracking"></iframe>
</section>
</figure>
<script>
(() => {{
  const model = new URL('calculator/Calculator.gltf', location.href).href;
  const tool = '{AUTHORING_TOOL}?engine=babylon&model=' + encodeURIComponent(model);
  document.getElementById('calc-khr-open').href = tool;
  document.getElementById('calc-khr-frame').src = tool;
}})();
</script>"""


def main():
    if len(sys.argv) != 3:
        sys.exit("usage: diagrams_page.py <dir> <sources>")
    folder, sources = Path(sys.argv[1]), Path(sys.argv[2])
    files = sorted(folder.glob("*.lot"))
    if not files:
        sys.exit(f"diagrams_page.py: no .lot files in {folder}")
    title = "vsrel_diagrams: the portable KHR_interactivity graphs of relations/examples"
    names = ",".join(json.dumps(f.name) for f in files)
    figures = "\n".join(figure(i, f, sources) for i, f in enumerate(files))
    players = calculator(folder)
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
{players}
</main>
<script src="{LOTTIE_WEB}"></script>
<script>
const reduce = window.matchMedia('(prefers-reduced-motion: reduce)').matches;
[{names}].forEach(async (n, i) => {{
  const m = document.getElementById('m' + i), btn = document.getElementById('b' + i), box = document.getElementById('a' + i);
  try {{
    const d = await (await fetch(n)).json();
    const a = lottie.loadAnimation({{container: box, renderer: 'svg', loop: false, autoplay: false, animationData: d,
      rendererSettings: {{title: n, description: (d.meta && d.meta.d) || n}}}});
    // A plain button whose label is its action (no aria-pressed): Pause while playing, Play when paused partway,
    // Replay when the run has ended.
    let held = reduce, started = false, ended = reduce, visible = false;
    const show = () => {{ btn.textContent = !a.isPaused ? 'Pause' : ended ? 'Replay' : 'Play'; }};
    const run = (from_start) => {{ if (from_start) a.goToAndPlay(0, true); else a.play(); started = true; ended = false; show(); }};
    a.addEventListener('DOMLoaded', () => {{ a.goToAndStop(reduce ? a.totalFrames - 1 : 0, true); show(); }});
    a.addEventListener('complete', () => {{ ended = true; show(); }});
    new IntersectionObserver((entries) => {{
      visible = entries[0].isIntersecting;
      if (visible && !held && !ended) run(!started);
      else if (!visible && !a.isPaused) {{ a.pause(); show(); }}
    }}, {{threshold: 0.5}}).observe(box);
    btn.addEventListener('click', () => {{
      if (!a.isPaused) {{ held = true; a.pause(); }}
      else {{ held = false; run(ended || !started); }}
      show();
    }});
  }} catch (e) {{ m.textContent = 'Could not load ' + n + ': ' + e.message; }}
}});
</script>
</html>
"""
    (folder / "index.html").write_text(page, encoding="utf-8")
    print(f"wrote {folder / 'index.html'} ({len(files)} diagrams)", file=sys.stderr)


if __name__ == "__main__":
    main()
