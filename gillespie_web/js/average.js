/* Multi-run averaging — JavaScript port of gillespie/average.py. */
(function (global) {
  'use strict';

  /* Split flat result rows into per-cycle runs (time restarts at zero). */
  function splitRuns(rows) {
    var runs = [], current = [], last = null;
    for (var i = 0; i < rows.length; i++) {
      var vals = rows[i].map(Number);
      if (last !== null && vals[0] < last) {
        runs.push(current);
        current = [];
      }
      current.push(vals);
      last = vals[0];
    }
    if (current.length) { runs.push(current); }
    return runs;
  }

  /* Column-wise mean and population standard deviation. */
  function averageRuns(runs) {
    if (!runs.length) { throw new Error('no runs to average'); }
    var ncols = runs[0][0].length;
    var lengths = new Set(runs.map(function (r) { return r.length; }));
    if (lengths.size !== 1) {
      throw new Error('runs have different numbers of output rows; cannot average');
    }
    for (var r = 0; r < runs.length; r++) {
      for (var i = 0; i < runs[r].length; i++) {
        if (runs[r][i].length !== ncols) {
          throw new Error('inconsistent column counts in results file');
        }
      }
    }
    var nCyc = runs.length;
    var rows = [];
    for (var k = 0; k < runs[0].length; k++) {
      var out = [runs[0][k][0], runs[0][k][1]];
      for (var c = 2; c < ncols; c++) {
        var vals = runs.map(function (run) { return run[k][c]; });
        var mean = vals.reduce(function (a, b) { return a + b; }, 0) / nCyc;
        var variance = vals.reduce(function (a, v) {
          return a + (v - mean) * (v - mean);
        }, 0) / nCyc;
        out.push(mean, Math.sqrt(variance));
      }
      rows.push(out);
    }
    return { rows: rows, ncols: ncols };
  }

  function averagedHeader(header, nSpecies) {
    header = Array.isArray(header) ? header : String(header).split(/\s+/);
    var species = header.length >= 2 + nSpecies
      ? header.slice(2, 2 + nSpecies)
      : [];
    while (species.length < nSpecies) {
      species.push('X' + (species.length + 1));
    }
    var cols = header.length >= 2 ? header.slice(0, 2) : ['time', 'temp'];
    species.forEach(function (name) {
      cols.push(name, name + '_sigma');
    });
    return cols.join('\t');
  }

  /* Rows -> tab-separated text for download. */
  function rowsToText(header, rows, numeric) {
    var fmt = global.GA.SSA.formatG;
    var lines = [header];
    for (var i = 0; i < rows.length; i++) {
      lines.push(rows[i].map(function (v) {
        return numeric ? fmt(Number(v)) : String(v);
      }).join('\t'));
    }
    return lines.join('\n') + '\n';
  }

  global.GA = global.GA || {};
  global.GA.Average = {
    splitRuns: splitRuns,
    averageRuns: averageRuns,
    averagedHeader: averagedHeader,
    rowsToText: rowsToText
  };
})(typeof window !== 'undefined' ? window : globalThis);
