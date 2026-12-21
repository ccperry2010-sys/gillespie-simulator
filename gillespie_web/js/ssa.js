/* Stochastic simulation algorithms — JavaScript port of gillespie/ssa.py.
 *
 *   * Gillespie direct method
 *   * Gibson-Bruck next reaction method (dependency graph + priority queue)
 *
 * Both sample the state on the fixed grid 0, step, 2*step, ... <= t_max.
 */
(function (global) {
  'use strict';

  var INF = Infinity;

  /* Formatting equivalent to Python's _fmt / "%.6g". */
  function formatG(v, p) {
    p = p || 6;
    if (v === 0) { return '0'; }
    if (Number.isInteger(v) && Math.abs(v) < 1e15) { return String(v); }
    var exp = Math.floor(Math.log10(Math.abs(v)));
    var s;
    if (exp < -4 || exp >= p) {
      var parts = v.toExponential(p - 1).split('e');
      var mantissa = parts[0].replace(/0+$/, '').replace(/\.$/, '');
      var e = parseInt(parts[1], 10);
      s = mantissa + 'e' + (e < 0 ? '-' : '+') + String(Math.abs(e)).padStart(2, '0');
    } else {
      var decimals = Math.max(0, p - 1 - exp);
      s = v.toFixed(decimals);
      if (s.indexOf('.') !== -1) { s = s.replace(/0+$/, '').replace(/\.$/, ''); }
    }
    return s;
  }

  function row(tOut, temp, x) {
    return [formatG(tOut), formatG(temp)].concat(x.map(formatG));
  }

  function fillAbsorbed(rows, x, tOut, tMax, step, tempAt) {
    var eps = 1e-12 * Math.max(1.0, Math.abs(tMax));
    while (tOut <= tMax + eps) {
      rows.push(row(tOut, tempAt(tOut), x));
      tOut += step;
    }
    return tOut;
  }

  /* Binary min-heap of (time, index) pairs, compared like Python tuples. */
  function MinHeap() { this.a = []; }
  MinHeap.prototype.size = function () { return this.a.length; };
  MinHeap.prototype._less = function (i, j) {
    var ai = this.a[i], aj = this.a[j];
    return ai[0] < aj[0] || (ai[0] === aj[0] && ai[1] < aj[1]);
  };
  MinHeap.prototype.push = function (time, index) {
    var a = this.a;
    a.push([time, index]);
    var i = a.length - 1;
    while (i > 0) {
      var par = (i - 1) >> 1;
      if (!this._less(i, par)) { break; }
      var t = a[i]; a[i] = a[par]; a[par] = t;
      i = par;
    }
  };
  MinHeap.prototype.pop = function () {
    var a = this.a;
    var top = a[0];
    var last = a.pop();
    if (a.length) {
      a[0] = last;
      var i = 0;
      for (;;) {
        var l = 2 * i + 1, r = l + 1, best = i;
        if (l < a.length && this._less(l, best)) { best = l; }
        if (r < a.length && this._less(r, best)) { best = r; }
        if (best === i) { break; }
        var t = a[i]; a[i] = a[best]; a[best] = t;
        i = best;
      }
    }
    return top;
  };

  /* ---------------- Gillespie direct method (generator) ---------------- */
  function* gillespieDirectGen(net, rng) {
    var rows = [];
    var x = net.copyCounts();
    var tempAt = function (t) { return net.tempAt(t); };
    var eps = 1e-12 * Math.max(1.0, Math.abs(net.tMax));
    var tOut = 0.0, t = 0.0;

    while (tOut <= net.tMax + eps) {
      yield net.tMax > 0 ? tOut / net.tMax : 1.0;
      var a = net.propensities(x, tempAt(Math.max(t, tOut)));
      var a0 = 0.0;
      for (var q = 0; q < a.length; q++) { a0 += a[q]; }
      if (a0 <= 0.0) {
        fillAbsorbed(rows, x, tOut, net.tMax, net.tStep, tempAt);
        break;
      }
      // waiting time tau = (1/a0) ln(1/r1)
      t += (-Math.log(1.0 - rng.random())) / a0;
      // select reaction from the cumulative distribution
      var target = rng.random() * a0;
      var mu = a.length - 1, cum = 0.0;
      for (var i = 0; i < a.length; i++) {
        cum += a[i];
        if (cum >= target && a[i] > 0.0) { mu = i; break; }
      }
      while (tOut < t && tOut <= net.tMax + eps) {
        rows.push(row(tOut, tempAt(tOut), x));
        tOut += net.tStep;
      }
      net.reactions[mu].apply(x);
    }
    return rows;
  }

  /* ---------------- Gibson-Bruck next reaction (generator) ------------- */
  function* nextReactionGen(net, rng) {
    var rows = [];
    var x = net.copyCounts();
    var tempAt = function (t) { return net.tempAt(t); };
    var eps = 1e-12 * Math.max(1.0, Math.abs(net.tMax));
    var tOut = 0.0;

    var graph = net.dependencyGraph();
    var temp = tempAt(0.0);
    var a = net.propensities(x, temp);
    var tput = [];
    var heap = new MinHeap();
    for (var j = 0; j < a.length; j++) {
      var aj = a[j];
      var tp = aj > 0 ? (-Math.log(1.0 - rng.random()) / aj) : INF;
      tput.push(tp);
      heap.push(tp, j);
    }

    while (heap.size()) {
      yield net.tMax > 0 ? Math.min(1.0, tOut / net.tMax) : 1.0;
      var popped = heap.pop();
      var tIn = popped[0], mu = popped[1];
      if (tput[mu] !== tIn) { continue; }  // stale heap entry
      if (tIn === INF || tIn > net.tMax + eps) {
        fillAbsorbed(rows, x, tOut, net.tMax, net.tStep, tempAt);
        break;
      }

      while (tOut < tIn && tOut <= net.tMax + eps) {
        rows.push(row(tOut, tempAt(tOut), x));
        tOut += net.tStep;
        temp = tempAt(tOut);
      }

      // fire and reschedule the fired reaction (fresh random draw)
      net.reactions[mu].apply(x);
      a[mu] = net.reactions[mu].propensity(x, temp);
      tput[mu] = a[mu] > 0 ? tIn + (-Math.log(1.0 - rng.random())) / a[mu] : INF;
      heap.push(tput[mu], mu);

      // reschedule every reaction downstream of the fired one
      var downstream = graph[mu].slice(1);
      for (var d = 0; d < downstream.length; d++) {
        var jj = downstream[d];
        var aOld = a[jj];
        a[jj] = net.reactions[jj].propensity(x, temp);
        if (a[jj] <= 0) {
          tput[jj] = INF;
        } else if (aOld <= 0) {
          tput[jj] = tIn + (-Math.log(1.0 - rng.random())) / a[jj];
        } else {
          // reuse the old random number (key property of the NRM)
          tput[jj] = tIn + (aOld / a[jj]) * (tput[jj] - tIn);
        }
        heap.push(tput[jj], jj);
      }
    }
    return rows;
  }

  function pickAlgorithm(method) {
    var m = String(method).trim().toLowerCase();
    if (['direct', 'gillespie', 'ssa', '0'].indexOf(m) !== -1) {
      return gillespieDirectGen;
    }
    if (['nrm', 'next', 'next_reaction', 'next-reaction', '1'].indexOf(m) !== -1) {
      return nextReactionGen;
    }
    throw new Error('unknown method "' + method + '" (use \'direct\' or \'nrm\')');
  }

  function prepare(net, cycles, method, seed, step) {
    if (step !== null && step !== undefined && step !== '') {
      step = parseFloat(step);
      if (step <= 0) { throw new Error('output step must be positive'); }
      net.tStep = step;
    } else {
      step = null;
    }
    return {
      algo: pickAlgorithm(method),
      rng: new global.GA.RNG(seed),
      header: net.header(),
      step: step
    };
  }

  /* Synchronous driver — handy for tests and small runs. */
  function runSimulationSync(net, cycles, method, seed, step) {
    var p = prepare(net, cycles, method, seed, step);
    var rows = [];
    for (var cyc = 0; cyc < cycles; cyc++) {
      var it = p.algo(net, p.rng);
      var res;
      while (!(res = it.next()).done) { /* drain */ }
      for (var i = 0; i < res.value.length; i++) { rows.push(res.value[i]); }
    }
    return { header: p.header, rows: rows };
  }

  /* Asynchronous driver: yields to the event loop every ~30 ms so progress
   * bars and buttons stay responsive even for long Monte-Carlo runs. */
  async function runSimulationAsync(net, cycles, method, seed, step,
                                    onProgress, shouldCancel) {
    var p = prepare(net, cycles, method, seed, step);
    var rows = [];
    var share = 1.0 / Math.max(1, cycles);
    var last = Date.now();

    for (var cyc = 0; cyc < cycles; cyc++) {
      var it = p.algo(net, p.rng);
      var cancelled = false;
      for (;;) {
        var res = it.next();
        if (res.done) {
          for (var i = 0; i < res.value.length; i++) { rows.push(res.value[i]); }
          break;
        }
        if (shouldCancel && shouldCancel()) {
          it.return();
          cancelled = true;
          break;
        }
        var now = Date.now();
        if (now - last >= 30) {
          last = now;
          if (onProgress) { onProgress((cyc + res.value) * share); }
          await new Promise(function (resolve) { setTimeout(resolve, 0); });
        }
      }
      if (cancelled) { break; }
    }
    return { header: p.header, rows: rows };
  }

  global.GA = global.GA || {};
  global.GA.SSA = {
    formatG: formatG,
    runSimulationSync: runSimulationSync,
    runSimulationAsync: runSimulationAsync,
    gillespieDirectGen: gillespieDirectGen,
    nextReactionGen: nextReactionGen
  };
})(typeof window !== 'undefined' ? window : globalThis);
