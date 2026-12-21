/* Dependency-free SVG chart with error bars, legend toggles and hover tooltip. */
(function (global) {
  'use strict';

  var NS = 'http://www.w3.org/2000/svg';
  var PALETTE = [
    '#4f46e5', '#dc2626', '#16a34a', '#7c3aed', '#ea580c',
    '#0891b2', '#a16207', '#c026d3', '#475569', '#65a30d'
  ];

  function svgEl(tag, attrs, text) {
    var e = document.createElementNS(NS, tag);
    if (attrs) {
      Object.keys(attrs).forEach(function (k) { e.setAttribute(k, attrs[k]); });
    }
    if (text !== undefined) { e.textContent = text; }
    return e;
  }

  function tickText(v) {
    if (v === 0) { return '0'; }
    return global.GA.SSA.formatG(v, 4);
  }

  function render(container, opts) {
    opts = opts || {};
    var series = opts.series || [];
    var state = { hidden: {}, series: series, opts: opts };
    container._chartState = state;

    var svg = svgEl('svg', { preserveAspectRatio: 'none' });
    var legend = document.createElement('div');
    legend.className = 'legend';
    var tooltip = document.createElement('div');
    tooltip.className = 'chart-tooltip hidden';
    while (container.firstChild) { container.removeChild(container.firstChild); }
    container.appendChild(svg);
    container.appendChild(legend);
    container.appendChild(tooltip);

    var hoverLine = null;
    var hoverDots = [];

    function draw() {
      while (svg.firstChild) { svg.removeChild(svg.firstChild); }
      hoverDots = [];
      hoverLine = null;
      tooltip.classList.add('hidden');

      var W = Math.max(container.clientWidth || 620, 360);
      var H = Math.max((container.clientHeight || 400) - 40, 220);
      svg.setAttribute('viewBox', '0 0 ' + W + ' ' + H);

      var L = 58, R = 18, T = 14, B = 38;
      var visible = [];
      series.forEach(function (s, i) {
        if (!state.hidden[i] && s.x && s.x.length) { visible.push({ s: s, i: i }); }
      });

      if (!visible.length) {
        svg.appendChild(svgEl('text', {
          x: W / 2, y: H / 2, 'text-anchor': 'middle',
          fill: '#94a3b8', 'font-size': 13
        }, 'No visible series'));
        return;
      }

      var xmin = Infinity, xmax = -Infinity;
      var ymin = Infinity, ymax = -Infinity;
      var dataNonNegative = true;
      visible.forEach(function (v) {
        var s = v.s;
        for (var k = 0; k < s.x.length; k++) {
          if (s.x[k] < xmin) { xmin = s.x[k]; }
          if (s.x[k] > xmax) { xmax = s.x[k]; }
          var yv = s.y[k];
          if (yv < ymin) { ymin = yv; }
          if (yv > ymax) { ymax = yv; }
          if (yv < 0) { dataNonNegative = false; }
          if (opts.showSigma && s.sigma && k < s.sigma.length) {
            if (yv - s.sigma[k] < ymin) { ymin = yv - s.sigma[k]; }
            if (yv + s.sigma[k] > ymax) { ymax = yv + s.sigma[k]; }
          }
        }
      });
      if (!isFinite(xmin) || !isFinite(ymin)) { return; }
      if (xmax === xmin) { xmax = xmin + 1; }
      if (ymax === ymin) { ymax = ymin + 1; }
      var ypad = (ymax - ymin) * 0.06;
      ymin -= ypad; ymax += ypad;
      if (dataNonNegative && ymin < 0) { ymin = 0; }

      function px(x) { return L + (x - xmin) / (xmax - xmin) * (W - L - R); }
      function py(y) { return (H - B) - (y - ymin) / (ymax - ymin) * (H - T - B); }

      // grid + tick labels
      var nx = 5, ny = 4, i;
      for (i = 0; i <= nx; i++) {
        var xv = xmin + (i / nx) * (xmax - xmin);
        var gx = px(xv);
        svg.appendChild(svgEl('line', {
          x1: gx, y1: T, x2: gx, y2: H - B, 'class': 'gridline'
        }));
        svg.appendChild(svgEl('text', {
          x: gx, y: H - B + 15, 'text-anchor': 'middle', 'class': 'tick-text'
        }, tickText(xv)));
      }
      for (i = 0; i <= ny; i++) {
        var yv = ymin + (i / ny) * (ymax - ymin);
        var gy = py(yv);
        svg.appendChild(svgEl('line', {
          x1: L, y1: gy, x2: W - R, y2: gy, 'class': 'gridline'
        }));
        svg.appendChild(svgEl('text', {
          x: L - 7, y: gy + 3, 'text-anchor': 'end', 'class': 'tick-text'
        }, tickText(yv)));
      }
      svg.appendChild(svgEl('line', {
        x1: L, y1: H - B, x2: W - R, y2: H - B, 'class': 'axis'
      }));
      svg.appendChild(svgEl('line', {
        x1: L, y1: T, x2: L, y2: H - B, 'class': 'axis'
      }));
      svg.appendChild(svgEl('text', {
        x: (L + W - R) / 2, y: H - 4, 'text-anchor': 'middle', 'class': 'axis-label'
      }, opts.xLabel || 'time'));
      svg.appendChild(svgEl('text', {
        x: 12, y: (T + H - B) / 2, 'text-anchor': 'middle',
        transform: 'rotate(-90 12 ' + ((T + H - B) / 2) + ')', 'class': 'axis-label'
      }, opts.yLabel || 'molecule count'));

      // error bars first, then lines on top
      visible.forEach(function (v) {
        var s = v.s;
        var color = s.color || PALETTE[v.i % PALETTE.length];
        if (opts.showSigma && s.sigma && s.sigma.length) {
          var stride = Math.max(1, Math.floor(s.x.length / 40));
          var g = svgEl('g', { 'class': 'sigma-line', stroke: color });
          for (var k = 0; k < s.x.length; k += stride) {
            var sg = s.sigma[k];
            if (!sg || sg <= 0) { continue; }
            var xe = px(s.x[k]);
            g.appendChild(svgEl('line', {
              x1: xe, y1: py(s.y[k] - sg), x2: xe, y2: py(s.y[k] + sg)
            }));
            g.appendChild(svgEl('line', {
              x1: xe - 2.5, y1: py(s.y[k] + sg), x2: xe + 2.5, y2: py(s.y[k] + sg)
            }));
            g.appendChild(svgEl('line', {
              x1: xe - 2.5, y1: py(s.y[k] - sg), x2: xe + 2.5, y2: py(s.y[k] - sg)
            }));
          }
          svg.appendChild(g);
        }
      });

      visible.forEach(function (v) {
        var s = v.s;
        var color = s.color || PALETTE[v.i % PALETTE.length];
        var pts = '';
        for (var k = 0; k < s.x.length; k++) {
          pts += px(s.x[k]).toFixed(2) + ',' + py(s.y[k]).toFixed(2) + ' ';
        }
        svg.appendChild(svgEl('polyline', {
          points: pts.trim(), 'class': 'series-line', stroke: color,
          'stroke-width': s.width || 2, opacity: s.opacity || 1
        }));
      });

      // hover elements
      hoverLine = svgEl('line', { 'class': 'hover-line', y1: T, y2: H - B });
      hoverLine.style.display = 'none';
      svg.appendChild(hoverLine);
      visible.forEach(function (v) {
        var dot = svgEl('circle', {
          r: 3.5, fill: v.s.color || PALETTE[v.i % PALETTE.length], 'class': 'hover-dot'
        });
        dot.style.display = 'none';
        svg.appendChild(dot);
        hoverDots.push(dot);
      });

      var overlay = svgEl('rect', {
        x: L, y: T, width: W - L - R, height: H - T - B, 'class': 'hover-overlay'
      });
      overlay.addEventListener('mousemove', function (e) {
        onHover(e, visible, W, H, L, R, T, B, xmin, xmax, px, py);
      });
      overlay.addEventListener('mouseleave', function () {
        tooltip.classList.add('hidden');
        hoverLine.style.display = 'none';
        hoverDots.forEach(function (d) { d.style.display = 'none'; });
      });
      svg.appendChild(overlay);

      // legend
      while (legend.firstChild) { legend.removeChild(legend.firstChild); }
      series.forEach(function (s, i) {
        var item = document.createElement('span');
        item.className = 'legend-item' + (state.hidden[i] ? ' off' : '');
        var sw = document.createElement('span');
        sw.className = 'legend-swatch';
        sw.style.background = s.color || PALETTE[i % PALETTE.length];
        item.appendChild(sw);
        item.appendChild(document.createTextNode(s.name));
        item.addEventListener('click', function () {
          if (state.hidden[i]) { delete state.hidden[i]; } else { state.hidden[i] = true; }
          draw();
        });
        legend.appendChild(item);
      });
    }

    function onHover(e, visible, W, H, L, R, T, B, xmin, xmax, px, py) {
      var rect = svg.getBoundingClientRect();
      var vx = (e.clientX - rect.left) / rect.width * W;
      var dataX = xmin + (vx - L) / (W - L - R) * (xmax - xmin);
      var base = visible[0].s.x;
      // binary search nearest index on the first visible series
      var lo = 0, hi = base.length - 1;
      while (lo < hi) {
        var mid = (lo + hi) >> 1;
        if (base[mid] < dataX) { lo = mid + 1; } else { hi = mid; }
      }
      var idx = lo;
      if (idx > 0 && Math.abs(base[idx - 1] - dataX) < Math.abs(base[idx] - dataX)) {
        idx -= 1;
      }
      var xval = base[idx];
      hoverLine.setAttribute('x1', px(xval));
      hoverLine.setAttribute('x2', px(xval));
      hoverLine.style.display = '';

      var html = '<b>t = ' + global.GA.SSA.formatG(xval) + '</b>';
      visible.forEach(function (v, j) {
        var s = v.s;
        if (idx >= s.x.length) { return; }
        var dot = hoverDots[j];
        dot.setAttribute('cx', px(s.x[idx]));
        dot.setAttribute('cy', py(s.y[idx]));
        dot.style.display = '';
        var color = s.color || PALETTE[v.i % PALETTE.length];
        var val = global.GA.SSA.formatG(s.y[idx]);
        if (opts.showSigma && s.sigma && idx < s.sigma.length) {
          val += ' ± ' + global.GA.SSA.formatG(s.sigma[idx]);
        }
        html += '<br><span style="color:' + color + '">' + s.name + '</span> ' + val;
      });
      tooltip.innerHTML = html;
      tooltip.classList.remove('hidden');
      var crect = container.getBoundingClientRect();
      var left = e.clientX - crect.left + 14;
      var top = e.clientY - crect.top - 12;
      if (left + tooltip.offsetWidth > crect.width - 8) {
        left = e.clientX - crect.left - tooltip.offsetWidth - 14;
      }
      tooltip.style.left = Math.max(4, left) + 'px';
      tooltip.style.top = Math.max(4, top) + 'px';
    }

    var lastW = 0, lastH = 0;
    function resizeDraw() {
      var w = container.clientWidth, h = container.clientHeight;
      if (w === lastW && h === lastH) { return; }
      lastW = w; lastH = h;
      draw();
    }
    if (global.ResizeObserver) {
      if (container._chartObserver) { container._chartObserver.disconnect(); }
      container._chartObserver = new ResizeObserver(resizeDraw);
      container._chartObserver.observe(container);
    } else {
      global.addEventListener('resize', resizeDraw);
    }
    draw();
    return state;
  }

  function clear(container) {
    if (container._chartObserver) {
      container._chartObserver.disconnect();
      container._chartObserver = null;
    }
    while (container.firstChild) { container.removeChild(container.firstChild); }
    var empty = document.createElement('div');
    empty.className = 'chart-empty';
    empty.textContent = 'Run a simulation to see the trajectories.';
    container.appendChild(empty);
  }

  global.GA = global.GA || {};
  global.GA.Chart = { render: render, clear: clear, PALETTE: PALETTE };
})(typeof window !== 'undefined' ? window : globalThis);
