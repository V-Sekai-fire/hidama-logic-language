// SPDX-License-Identifier: Apache-2.0
// lotview.js: a large-image viewer for a .lot. OpenSeadragon shows what never changes as a Deep Zoom image
// (<name>.dzi, baked by lot_to_deepzoom.py), loaded a tile at a time and zoomed and panned by mouse, touch and keyboard;
// ThorVG (@thorvg/webcanvas, WebAssembly) draws the run (<name>.run.lot) over the tiles each frame, as vectors, in the
// same pan and zoom. Needs OpenSeadragon and ThorVG's webcanvas loaded first.
//
//   const view = await LotView.create(element, {dzi, run, prefixUrl, wasm});
//   view.play(fromStart); view.pause(); view.end();  view.playing, view.ended
//   element.addEventListener('lotview-ended', ...)
(function () {
  let thorvg = null;
  const engine = (wasm) => thorvg || (thorvg = ThorVG.init({renderer: 'sw', locateFile: (file) => wasm + file}));

  async function create(element, options) {
    const viewer = OpenSeadragon({element, tileSources: options.dzi, prefixUrl: options.prefixUrl, showNavigator: true,
      navigatorPosition: 'TOP_RIGHT', visibilityRatio: 0.5, maxZoomPixelRatio: 4, gestureSettingsMouse: {scrollToZoom: false}});
    const [TVG, text] = await Promise.all([engine(options.wasm), fetch(options.run).then((r) => r.text())]);
    const lot = JSON.parse(text);
    const last = lot.op - lot.ip - 1;
    const overlay = document.createElement('canvas');
    overlay.setAttribute('aria-hidden', 'true');
    overlay.style.cssText = 'position:absolute;left:0;top:0;width:100%;height:100%;pointer-events:none';
    viewer.canvas.appendChild(overlay);
    let canvas = null;
    const animation = new TVG.LottieAnimation();
    animation.load(text);
    const picture = animation.picture;
    picture.size(lot.w, lot.h);
    let frame = 0, start = 0, from = 0, queued = false;
    const view = {playing: false, ended: false, frames: last + 1};
    // The run's place on screen: the tiled image's top-left corner and its scale, in device pixels.
    const draw = () => {
      queued = false;
      const item = viewer.world.getItemAt(0);
      if (!item) return;
      const dpr = window.devicePixelRatio || 1;
      const width = Math.max(1, Math.round(overlay.clientWidth * dpr)), height = Math.max(1, Math.round(overlay.clientHeight * dpr));
      if (!canvas) {
        overlay.width = width;
        overlay.height = height;
        canvas = new TVG.Canvas(overlay, {width, height, enableDevicePixelRatio: false});
        canvas.add(picture);
      } else if (overlay.width !== width || overlay.height !== height) {
        overlay.width = width;
        overlay.height = height;
        canvas.resize(width, height);
      }
      const origin = item.imageToViewerElementCoordinates(new OpenSeadragon.Point(0, 0));
      const corner = item.imageToViewerElementCoordinates(new OpenSeadragon.Point(item.getContentSize().x, 0));
      picture.scale((corner.x - origin.x) / lot.w * dpr);
      picture.translate(origin.x * dpr, origin.y * dpr);
      animation.frame(frame);
      canvas.update().render();
    };
    const redraw = () => { if (!queued) { queued = true; requestAnimationFrame(draw); } };
    viewer.addHandler('update-viewport', redraw);
    viewer.addHandler('resize', redraw);
    const tick = (now) => {
      if (!view.playing) return;
      frame = Math.min(last, from + (now - start) / 1000 * lot.fr);
      draw();
      if (frame >= last) {
        view.playing = false;
        view.ended = true;
        element.dispatchEvent(new Event('lotview-ended'));
      } else requestAnimationFrame(tick);
    };
    view.play = (fromStart) => {
      from = fromStart || view.ended ? 0 : frame;
      start = performance.now();
      view.playing = true;
      view.ended = false;
      requestAnimationFrame(tick);
    };
    view.pause = () => { view.playing = false; };
    view.end = () => { view.playing = false; view.ended = true; frame = last; redraw(); };
    view.viewer = viewer;
    viewer.addOnceHandler('open', redraw);
    return view;
  }

  window.LotView = {create};
})();
