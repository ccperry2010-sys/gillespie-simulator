/* Application wiring for the browser simulator. */
(function () {
  'use strict';

  var GA = window.GA;
  var $ = function (id) { return document.getElementById(id); };
  var NUM = /^[+-]?(\d+\.?\d*|\.\d+)([eE][+-]?\d+)?$/;
  var PALETTE = GA.Chart.PALETTE;

  var state = {
    running: false,
    cancel: false,
    last: null,
    mode: 'file',
    selectedSpecies: -1,
    species: [['A', '100'], ['B', '0'], ['C', '0'], ['D', '0']]
  };

  var EXAMPLES = {
    decay: [
      'rxn_sp', '3 4', '',
      'initial_parm', '10 0.05', 'end', '',
      'initial_conditions', 'A\t100', 'B\t0', 'C\t0', 'D\t0', 'end', '',
      'rate_constant', '1', '2', '3', 'end', '',
      'reaction', 'A -> B', 'B -> C', 'C -> D', 'end', ''
    ].join('\n'),
    birthdeath: [
      'rxn_sp', '3 2', '',
      'initial_parm', '15 0.05', 'end', '',
      'initial_conditions', 'A\t0', 'B\t0', 'end', '',
      'rate_constant', '20', '0.5', '0.3', 'end', '',
      'reaction', '0 -> A', 'A -> B', 'B -> 0', 'end', ''
    ].join('\n'),
    dimer: [
      'rxn_sp', '2 2', '',
      'initial_parm', '20 0.05', 'end', '',
      'initial_conditions', 'A\t200', 'B\t0', 'end', '',
      'rate_constant', '0.05', '0.1', 'end', '',
      'reaction', '2 A -> B', 'B -> 0', 'end', ''
    ].join('\n')
  };
  EXAMPLES.lacoperon = GA.LAC_OPERON_EXAMPLE;

  /* ------------------------------ helpers ---------------------------- */
  function log(text, cls) {
    var box = $('log');
    var line = document.createElement('div');
    var time = document.createElement('span');
    time.className = 'time';
    time.textContent = '[' + new Date().toLocaleTimeString() + '] ';
    line.appendChild(time);
    var msg = document.createElement('span');
    if (cls) { msg.className = cls; }
    msg.textContent = text;
    line.appendChild(msg);
    box.appendChild(line);
    box.scrollTop = box.scrollHeight;
  }

  function setStatus(text) { $('status').textContent = text; }
  function setProgress(frac) {
    var value = Math.max(0, Math.min(1, frac));
    setProgress._last = value;
    $('progress-bar').style.width = (value * 100) + '%';
  }
  function showError(text) {
    var banner = $('error-banner');
    banner.textContent = text;
    banner.classList.remove('hidden');
    clearTimeout(showError._timer);
    showError._timer = setTimeout(function () { banner.classList.add('hidden'); }, 6000);
  }
  function clearError() { $('error-banner').classList.add('hidden'); }

  function download(filename, text) {
    var blob = new Blob([text], { type: 'text/plain;charset=utf-8' });
    var url = URL.createObjectURL(blob);
    var a = document.createElement('a');
    a.href = url;
    a.download = filename;
    document.body.appendChild(a);
    a.click();
    document.body.removeChild(a);
    setTimeout(function () { URL.revokeObjectURL(url); }, 1000);
  }

  function setRunning(running, mode) {
    state.running = running;
    $('file-run').disabled = running;
    $('builder-run').disabled = running;
    $('file-cancel').disabled = !running;
    $('builder-cancel').disabled = !running;
    $('file-run').textContent = running ? 'Running…' : 'Run simulation';
    $('builder-run').textContent = running ? 'Running…' : 'Write input & Run';
  }

  function isNum(v) { return NUM.test(String(v).trim()); }

  /* ------------------------------- tabs ------------------------------ */
  function initTabs() {
    $('mode-tabs').addEventListener('click', function (e) {
      var btn = e.target.closest('.tab');
      if (!btn) { return; }
      document.querySelectorAll('#mode-tabs .tab').forEach(function (t) {
        t.classList.toggle('active', t === btn);
      });
      $('mode-file').classList.toggle('hidden', btn.dataset.mode !== 'file');
      $('mode-builder').classList.toggle('hidden', btn.dataset.mode !== 'builder');
      state.mode = btn.dataset.mode;
      if (state.mode === 'builder') { updatePreview(); }
    });

    $('result-tabs').addEventListener('click', function (e) {
      var btn = e.target.closest('.tab');
      if (!btn) { return; }
      document.querySelectorAll('#result-tabs .tab').forEach(function (t) {
        t.classList.toggle('active', t === btn);
      });
      ['plot', 'data', 'log'].forEach(function (name) {
        $('result-' + name).classList.toggle('hidden', btn.dataset.result !== name);
      });
    });
  }

  /* ---------------------------- input mode --------------------------- */
  function loadExample(key) {
    $('input-text').value = EXAMPLES[key] || EXAMPLES.decay;
    $('file-name').value = {
      decay: 'results',
      birthdeath: 'birthdeath_results',
      dimer: 'dimer_results',
      lacoperon: 'lac_operon_results'
    }[key] || 'results';
  }

  function initInputMode() {
    $('load-example').addEventListener('click', function () {
      loadExample($('example-select').value);
    });
    $('example-select').addEventListener('change', function () {
      loadExample($('example-select').value);
    });
    $('input-file').addEventListener('change', function (e) {
      var file = e.target.files && e.target.files[0];
      if (!file) { return; }
      var reader = new FileReader();
      reader.onload = function () {
        $('input-text').value = reader.result;
        $('file-name').value = file.name.replace(/\.[^.]+$/, '') + '_results';
        log('Loaded input file: ' + file.name);
      };
      reader.onerror = function () { showError('Could not read ' + file.name); };
      reader.readAsText(file);
      e.target.value = '';
    });
  }

  /* -------------------------- species table -------------------------- */
  function renderSpecies() {
    var tbody = $('species-body');
    tbody.innerHTML = '';
    if (!state.species.length) {
      var tr = tbody.insertRow();
      var td = tr.insertCell();
      td.colSpan = 2;
      td.className = 'species-empty';
      td.textContent = 'No species yet';
      return;
    }
    state.species.forEach(function (row, i) {
      var tr = tbody.insertRow();
      tr.dataset.index = String(i);
      if (i === state.selectedSpecies) { tr.className = 'selected'; }
      tr.insertCell().textContent = row[0];
      tr.insertCell().textContent = row[1];
      tr.addEventListener('click', function () {
        state.selectedSpecies = i;
        renderSpecies();
      });
    });
  }

  function addSpecies() {
    var name = $('species-name').value.trim();
    var count = $('species-count').value.trim();
    if (!name || !isNum(count)) {
      showError('Enter a species name and a numeric count.');
      return;
    }
    var found = state.species.findIndex(function (s) { return s[0] === name; });
    if (found === -1) {
      state.species.push([name, count]);
      found = state.species.length - 1;
    } else {
      state.species[found][1] = count;
    }
    state.selectedSpecies = found;
    $('species-name').value = '';
    $('species-count').value = '';
    renderSpecies();
    updatePreview();
  }

  function removeSpecies() {
    if (state.selectedSpecies < 0 || state.selectedSpecies >= state.species.length) {
      showError('Select a species row first.');
      return;
    }
    var removed = new Set([state.species[state.selectedSpecies][0]]);
    state.species.splice(state.selectedSpecies, 1);
    state.selectedSpecies = -1;

    // cascade: drop reactions referencing removed species, with their rates
    var lines = reactionLines();
    var rates = $('builder-rates').value.split(/[,\s]+/).filter(Boolean);
    var keptLines = [], keptRates = [];
    lines.forEach(function (line, i) {
      var names = line.match(/[A-Za-z_]\w*/g) || [];
      if (names.some(function (n) { return removed.has(n); })) { return; }
      keptLines.push(line);
      if (i < rates.length) { keptRates.push(rates[i]); }
    });
    var dropped = lines.length - keptLines.length;
    $('builder-reactions').value = keptLines.join('\n') + (keptLines.length ? '\n' : '');
    $('builder-rates').value = keptRates.join(', ');
    renderSpecies();
    updatePreview();
    log('Removed ' + Array.from(removed).join(', ') +
      (dropped ? ' and ' + dropped + ' reaction(s) that used it' : ''));
  }

  function reactionLines() {
    return $('builder-reactions').value.split(/\r?\n/)
      .map(function (s) { return s.trim(); }).filter(Boolean);
  }

  /* ----------------------- builder input generation ------------------ */
  function generateBuilderInput() {
    if (!state.species.length) { throw new Error('add at least one species'); }
    var names = state.species.map(function (s) { return s[0].trim(); });
    var counts = state.species.map(function (s) { return s[1].trim(); });
    counts.forEach(function (c, i) {
      if (!isNum(c)) { throw new Error('invalid initial count "' + c + '" for species ' + names[i]); }
    });
    if (new Set(names).size !== names.length) {
      throw new Error('species names must be unique');
    }

    var reactions = reactionLines();
    if (!reactions.length) { throw new Error('enter at least one reaction'); }
    var rates = $('builder-rates').value.split(/[,\s]+/).filter(Boolean);
    rates.forEach(function (r) {
      if (!isNum(r)) { throw new Error('invalid rate constant "' + r + '"'); }
    });
    if (rates.length !== reactions.length) {
      throw new Error(reactions.length + ' reactions need ' + reactions.length +
        ' rate constants, got ' + rates.length);
    }

    var tmax = $('builder-tmax').value.trim();
    var step = $('builder-step').value.trim();
    [[tmax, 't_max'], [step, 'output step']].forEach(function (pair) {
      if (!isNum(pair[0]) || parseFloat(pair[0]) <= 0) {
        throw new Error(pair[1] + ' must be a positive number, got "' + pair[0] + '"');
      }
    });

    var lines = ['rxn_sp', reactions.length + ' ' + names.length, '',
      'initial_parm', tmax + ' ' + step, 'end', '', 'initial_conditions'];
    names.forEach(function (n, i) { lines.push(n + '\t' + counts[i]); });
    lines.push('end', '', 'rate_constant');
    lines = lines.concat(rates);
    lines.push('end', '', 'reaction');
    lines = lines.concat(reactions);
    lines.push('end', '');
    return lines.join('\n');
  }

  function updatePreview() {
    var count = reactionLines().length;
    $('builder-rxn-count').textContent = '(' + count + ' reaction' +
      (count === 1 ? '' : 's') + ' → ' + count + ' rate constants expected)';
    try {
      $('builder-preview').textContent = generateBuilderInput();
    } catch (e) {
      $('builder-preview').textContent = 'Input error: ' + e.message;
    }
  }

  function initBuilderMode() {
    ['builder-reactions', 'builder-rates', 'builder-tmax', 'builder-step',
      'species-name', 'species-count'].forEach(function (id) {
      $(id).addEventListener('input', updatePreview);
    });
    $('species-add').addEventListener('click', addSpecies);
    $('species-remove').addEventListener('click', removeSpecies);
    $('species-name').addEventListener('keydown', function (e) {
      if (e.key === 'Enter') { addSpecies(); }
    });
    renderSpecies();
    updatePreview();
  }

  /* ------------------------------ run -------------------------------- */
  function readParams(mode) {
    return {
      mode: mode,
      method: $(mode + '-method').value,
      cycles: parseInt($(mode + '-cycles').value, 10),
      seed: parseInt($(mode + '-seed').value, 10),
      step: mode === 'file' ? ($('file-step').value.trim() || null)
        : $('builder-step').value.trim(),
      name: ($(mode + '-name').value.trim() || 'results')
    };
  }

  function validateParams(p) {
    if (!Number.isInteger(p.cycles) || p.cycles < 1) {
      throw new Error('cycles must be a positive integer');
    }
    if (!Number.isInteger(p.seed)) { throw new Error('seed must be an integer'); }
    if (p.step !== null && (!isNum(p.step) || parseFloat(p.step) <= 0)) {
      throw new Error('output step must be a positive number');
    }
  }

  async function startRun(mode) {
    if (state.running) {
      state.cancel = true;
      setStatus('Cancelling…');
      $('file-cancel').disabled = true;
      $('builder-cancel').disabled = true;
      return;
    }
    clearError();
    var net, inputText, params;
    try {
      params = readParams(mode);
      validateParams(params);
      inputText = mode === 'file' ? $('input-text').value : generateBuilderInput();
      if (!inputText.trim()) { throw new Error('paste or load an input file first'); }
      net = GA.Parser.parseInput(inputText);
    } catch (e) {
      showError(e.message);
      log('Input error: ' + e.message, 'err');
      return;
    }

    setRunning(true, mode);
    state.cancel = false;
    setProgress(0);
    log('--- ' + (mode === 'file' ? 'input file' : 'generated input') +
      ' | method=' + params.method + ' cycles=' + params.cycles +
      ' seed=' + params.seed + ' step=' + (params.step || 'from file') +
      ' | ' + net.nReactions + ' reactions, ' + net.nSpecies + ' species (' +
      net.species.join(', ') + ')');
    setStatus('Running ' + params.cycles + ' cycle(s) with the ' + params.method + ' method…');

    var started = performance.now();
    try {
      var result = await GA.SSA.runSimulationAsync(
        net, params.cycles, params.method, params.seed, params.step,
        function (frac) { setProgress(frac); },
        function () { return state.cancel; });
      onDone(result, net, params, (performance.now() - started) / 1000,
        state.cancel, inputText);
    } catch (e) {
      showError(e.message);
      log('Run failed: ' + e.message, 'err');
      setStatus('Failed.');
    } finally {
      setRunning(false, mode);
    }
  }

  function onDone(result, net, params, seconds, cancelled, inputText) {
    setProgress(cancelled ? setProgress._last || 0 : 1);
    var runs = GA.Average.splitRuns(result.rows);
    var avg = null;
    if (runs.length > 1) {
      try {
        avg = GA.Average.averageRuns(runs);
      } catch (e) {
        log('averaging failed: ' + e.message, 'err');
      }
    }
    state.last = {
      result: result, net: net, params: params, runs: runs, avg: avg,
      inputText: inputText, seconds: seconds
    };

    var msg = (cancelled ? 'Cancelled after ' : 'Finished in ') + seconds.toFixed(2) +
      's — ' + result.rows.length + ' rows written (' + runs.length + ' cycle(s))';
    setStatus(msg);
    log(msg, cancelled ? 'err' : 'ok');
    $('download-raw').disabled = false;
    $('download-avg').disabled = !avg;

    populateCycles(runs.length);
    renderPlot();
    renderStats();
    renderDataTable();
    switchResult('plot');
  }

  function switchResult(name) {
    document.querySelectorAll('#result-tabs .tab').forEach(function (t) {
      t.classList.toggle('active', t.dataset.result === name);
    });
    ['plot', 'data', 'log'].forEach(function (n) {
      $('result-' + n).classList.toggle('hidden', n !== name);
    });
  }

  function populateCycles(count) {
    var sel = $('plot-cycle');
    sel.innerHTML = '';
    for (var i = 0; i < count; i++) {
      var opt = document.createElement('option');
      opt.value = String(i);
      opt.textContent = 'Cycle ' + (i + 1);
      sel.appendChild(opt);
    }
  }

  /* ----------------------------- plotting ---------------------------- */
  function renderPlot() {
    var L = state.last;
    if (!L) { return; }
    var header = L.result.header.split(/\s+/);
    var species = header.slice(2);
    var mode = $('plot-mode').value;
    var wantSigma = $('show-sigma').checked;
    $('plot-cycle').classList.toggle('hidden', mode !== 'single');

    var series = [];
    var useAvg = (mode === 'avg' || (mode === 'auto' && L.runs.length > 1)) && L.avg;
    if (useAvg) {
      var t = L.avg.rows.map(function (r) { return r[0]; });
      species.forEach(function (name, k) {
        series.push({
          name: name, color: PALETTE[k % PALETTE.length],
          x: t,
          y: L.avg.rows.map(function (r) { return r[2 + 2 * k]; }),
          sigma: L.avg.rows.map(function (r) { return r[3 + 2 * k]; })
        });
      });
    } else if (mode === 'all') {
      var maxRuns = Math.min(L.runs.length, 30);
      for (var r = 0; r < maxRuns; r++) {
        species.forEach(function (name, k) {
          series.push({
            name: name + ' · #' + (r + 1),
            color: PALETTE[k % PALETTE.length],
            x: L.runs[r].map(function (row) { return row[0]; }),
            y: L.runs[r].map(function (row) { return row[2 + k]; }),
            width: 1.2, opacity: 0.6
          });
        });
      }
    } else {
      var idx = Math.max(0, Math.min(L.runs.length - 1,
        parseInt($('plot-cycle').value || '0', 10)));
      var run = L.runs[idx] || [];
      species.forEach(function (name, k) {
        series.push({
          name: name, color: PALETTE[k % PALETTE.length],
          x: run.map(function (row) { return row[0]; }),
          y: run.map(function (row) { return row[2 + k]; })
        });
      });
    }

    GA.Chart.render($('chart'), {
      series: series,
      showSigma: wantSigma && !!useAvg,
      xLabel: 'time',
      yLabel: 'molecule count'
    });
  }

  /* ------------------------- data + statistics ----------------------- */
  function renderStats() {
    var L = state.last;
    var items = [
      ['Reactions', L.net.nReactions],
      ['Species', L.net.nSpecies],
      ['t_max', GA.SSA.formatG(L.net.tMax)],
      ['Output step', GA.SSA.formatG(L.net.tStep)],
      ['Method', L.params.method === 'nrm' ? 'Next reaction' : 'Gillespie direct'],
      ['Cycles', L.params.cycles],
      ['Seed', L.params.seed],
      ['Rows', L.result.rows.length],
      ['Time', L.seconds.toFixed(2) + ' s']
    ];
    $('stats').innerHTML = items.map(function (it) {
      return '<div class="stat"><div class="k">' + it[0] +
        '</div><div class="v">' + String(it[1]) + '</div></div>';
    }).join('');
  }

  function renderDataTable() {
    var L = state.last;
    var header = L.result.header.split(/\s+/);
    var rows, note;
    if (L.avg) {
      header = GA.Average.averagedHeader(header, L.net.nSpecies).split('\t');
      rows = L.avg.rows;
      note = 'Showing mean ± sigma over ' + L.runs.length + ' cycles.';
    } else {
      rows = L.runs[0] || [];
      note = 'Single cycle — run with more than one cycle to get averaged data.';
    }
    var max = 200;
    var html = '<thead><tr>' + header.map(function (h) {
      return '<th>' + h + '</th>';
    }).join('') + '</tr></thead><tbody>';
    for (var i = 0; i < Math.min(max, rows.length); i++) {
      html += '<tr>' + rows[i].map(function (v) {
        return '<td>' + GA.SSA.formatG(Number(v)) + '</td>';
      }).join('') + '</tr>';
    }
    html += '</tbody>';
    $('data-table').innerHTML = html;
    $('data-note').textContent = note + ' Showing ' + Math.min(max, rows.length) +
      ' of ' + rows.length + ' output points.';
  }

  /* ---------------------------- downloads ---------------------------- */
  function initDownloads() {
    $('download-raw').addEventListener('click', function () {
      var L = state.last;
      if (!L) { return; }
      download(L.params.name + '.txt',
        GA.Average.rowsToText(L.result.header, L.result.rows, false));
      log('Downloaded ' + L.params.name + '.txt');
    });
    $('download-avg').addEventListener('click', function () {
      var L = state.last;
      if (!L || !L.avg) { return; }
      var header = GA.Average.averagedHeader(
        L.result.header.split(/\s+/), L.net.nSpecies);
      download(L.params.name + '_avg.txt',
        GA.Average.rowsToText(header, L.avg.rows, true));
      log('Downloaded ' + L.params.name + '_avg.txt');
    });
    $('file-download-input').addEventListener('click', function () {
      var text = $('input-text').value;
      if (!text.trim()) { showError('Nothing to download yet.'); return; }
      download('input.txt', text);
    });
    $('builder-download-input').addEventListener('click', function () {
      try {
        download('my_reactions.txt', generateBuilderInput());
      } catch (e) {
        showError(e.message);
      }
    });
  }

  /* ------------------------------ init ------------------------------- */
  document.addEventListener('DOMContentLoaded', function () {
    initTabs();
    initInputMode();
    initBuilderMode();
    initDownloads();

    $('file-run').addEventListener('click', function () { startRun('file'); });
    $('builder-run').addEventListener('click', function () { startRun('builder'); });
    $('file-cancel').addEventListener('click', function () { startRun(state.mode); });
    $('builder-cancel').addEventListener('click', function () { startRun(state.mode); });

    $('plot-mode').addEventListener('change', renderPlot);
    $('plot-cycle').addEventListener('change', renderPlot);
    $('show-sigma').addEventListener('change', renderPlot);

    setProgress(0);
    loadExample('decay');
    log('Ready — edit the input, then click Run simulation.');
  });
})();
