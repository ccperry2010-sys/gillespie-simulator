/* Input file parser — JavaScript port of gillespie/parser.py.
 *
 * Accepts the same plain-text format as the original MFC program
 * (see README.md / testdata.txt in the parent project).
 */
(function (global) {
  'use strict';

  var NUMBER = /^[+-]?(\d+\.?\d*|\.\d+)([eE][+-]?\d+)?$/;
  var KEYWORDS = ['rxn_sp', 'initial_parm', 'initial_conditions',
    'rate_constant', 'temp_parm', 'v_constant', 'reaction'];

  function InputError(message) {
    this.name = 'InputError';
    this.message = message;
    this.stack = new Error(message).stack;
  }
  InputError.prototype = Object.create(Error.prototype);
  InputError.prototype.constructor = InputError;

  function isNumber(tok) { return NUMBER.test(tok); }

  function afterKeyword(line, keyword) {
    var i = line.indexOf(keyword);
    return i === -1 ? '' : line.slice(i + keyword.length);
  }

  /* Collects numbers/lines the way the C++ parser's mixed >>/getline reads
   * did: numbers may continue onto following lines until an "end" marker or
   * a non-numeric line is met. */
  function Section(lines, start, rest) {
    this.lines = lines;
    this.i = start;
    this.rest = rest;
    this.hitEnd = false;
  }

  Section.prototype.takeNumbers = function (count) {
    var out = [];
    var toks = this.rest.split(/\s+/).filter(Boolean);
    while (out.length < count) {
      var tok;
      if (toks.length) {
        tok = toks.shift();
      } else {
        if (this.i >= this.lines.length) { break; }
        var line = this.lines[this.i++];
        if (line.trim().toLowerCase() === 'end') {
          this.hitEnd = true;
          break;
        }
        toks = line.split(/\s+/).filter(Boolean);
        if (!toks.length) { continue; }
        if (!isNumber(toks[0])) {
          this.hitEnd = true;
          break;
        }
        tok = toks.shift();
      }
      if (!isNumber(tok)) {
        throw new InputError('expected a number, found "' + tok + '"');
      }
      out.push(parseFloat(tok));
    }
    this.rest = toks.join(' ');
    return out;
  };

  Section.prototype.takeLines = function (count) {
    var out = [];
    while (out.length < count) {
      if (this.i >= this.lines.length) { break; }
      var line = this.lines[this.i++];
      var stripped = line.trim();
      if (!stripped) { continue; }
      if (stripped.toLowerCase() === 'end') {
        this.hitEnd = true;
        break;
      }
      if (KEYWORDS.some(function (k) { return stripped.indexOf(k) !== -1; })) {
        break;
      }
      out.push(stripped);
    }
    return out;
  };

  function parseInput(text) {
    var lines = String(text).split(/\r?\n/);
    var nRxn = null, nSp = null;
    var tMax = null, tStep = null;
    var species = [], counts = [], rates = [], reactionsTxt = [];
    var temp = null, hrate = 0.0, arrhenius = [];

    var i = 0;
    while (i < lines.length) {
      var line = lines[i++];
      var sec;
      if (line.indexOf('rxn_sp') !== -1) {
        sec = new Section(lines, i, afterKeyword(line, 'rxn_sp'));
        var vals = sec.takeNumbers(2);
        i = sec.i;
        if (vals.length < 2) {
          throw new InputError('rxn_sp needs two integers: <#reactions> <#species>');
        }
        nRxn = Math.trunc(vals[0]);
        nSp = Math.trunc(vals[1]);
        if (nRxn <= 0 || nSp <= 0) {
          throw new InputError('rxn_sp: reaction and species counts must be positive');
        }
      } else if (line.indexOf('initial_parm') !== -1) {
        sec = new Section(lines, i, afterKeyword(line, 'initial_parm'));
        vals = sec.takeNumbers(2);
        i = sec.i;
        if (!vals.length) {
          throw new InputError('initial_parm needs <t_max> [step]');
        }
        tMax = vals[0];
        tStep = vals.length > 1 ? vals[1] : tMax / 100.0;
        if (tMax <= 0) { throw new InputError('initial_parm: t_max must be positive'); }
        if (tStep <= 0) { throw new InputError('initial_parm: step must be positive'); }
      } else if (line.indexOf('initial_conditions') !== -1) {
        sec = new Section(lines, i, afterKeyword(line, 'initial_conditions'));
        i = sec.i;
        var pairs = sec.takeLines(1e6);
        pairs.forEach(function (row) {
          var parts = row.split(/\s+/);
          if (parts.length < 2 || !isNumber(parts[1])) {
            throw new InputError('initial_conditions: expected \'name value\', found "' + row + '"');
          }
          species.push(parts[0]);
          counts.push(parseFloat(parts[1]));
          if (counts[counts.length - 1] < 0) {
            throw new InputError('initial_conditions: counts must be non-negative');
          }
        });
        i = sec.i;
      } else if (line.indexOf('rate_constant') !== -1) {
        sec = new Section(lines, i, afterKeyword(line, 'rate_constant'));
        rates = sec.takeNumbers(1e6);
        i = sec.i;
      } else if (line.indexOf('temp_parm') !== -1) {
        sec = new Section(lines, i, afterKeyword(line, 'temp_parm'));
        vals = sec.takeNumbers(2);
        i = sec.i;
        if (vals.length < 2) {
          throw new InputError('temp_parm needs <T0> <heating rate>');
        }
        temp = vals[0];
        hrate = vals[1];
        if (temp < 0) { throw new InputError('temp_parm: T0 must be non-negative'); }
        if (hrate < 0) { throw new InputError('temp_parm: heating rate must be non-negative'); }
      } else if (line.indexOf('v_constant') !== -1) {
        sec = new Section(lines, i, afterKeyword(line, 'v_constant'));
        i = sec.i;
        var rows = sec.takeLines(1e6);
        rows.forEach(function (row) {
          var parts = row.split(/\s+/);
          if (parts.length < 2 || !isNumber(parts[0]) || !isNumber(parts[1])) {
            throw new InputError('v_constant: expected \'mu Ea\', found "' + row + '"');
          }
          var v = parseFloat(parts[0]);
          var ea = parseFloat(parts[1]);
          if (v < 0 || ea < 0) {
            throw new InputError('v_constant: mu and Ea must be non-negative');
          }
          arrhenius.push([v, ea]);
        });
      } else if (line.indexOf('reaction') !== -1) {
        sec = new Section(lines, i, afterKeyword(line, 'reaction'));
        reactionsTxt = sec.takeLines(1e6);
        i = sec.i;
      }
      // blank lines, 'end' and comments are ignored
    }

    // validation (same checks as the C++ MatrixEx exceptions)
    if (nRxn === null) { throw new InputError('missing \'rxn_sp\' section'); }
    if (tMax === null) { throw new InputError('missing \'initial_parm\' section'); }
    if (!species.length) { throw new InputError('missing \'initial_conditions\' section'); }
    if (!reactionsTxt.length) { throw new InputError('missing \'reaction\' section'); }
    if (species.length !== nSp) {
      throw new InputError('expected ' + nSp + ' species in initial_conditions, found ' + species.length);
    }
    if (reactionsTxt.length !== nRxn) {
      throw new InputError('expected ' + nRxn + ' reactions, found ' + reactionsTxt.length);
    }
    var useArrhenius = arrhenius.length > 0;
    if (useArrhenius && arrhenius.length !== nRxn) {
      throw new InputError('expected ' + nRxn + ' (mu Ea) rows in v_constant, found ' + arrhenius.length);
    }
    if (!useArrhenius) {
      if (!rates.length) { throw new InputError('missing \'rate_constant\' section'); }
      if (rates.length !== nRxn) {
        throw new InputError('expected ' + nRxn + ' rate constants, found ' + rates.length);
      }
    }

    var index = {};
    species.forEach(function (name, k) { index[name] = k; });
    var reactions = [];
    for (var k = 0; k < reactionsTxt.length; k++) {
      var rxn;
      try {
        rxn = global.GA.Model.parseReaction(reactionsTxt[k], index, k);
      } catch (exc) {
        throw new InputError(exc.message);
      }
      if (useArrhenius) {
        var vEa = arrhenius[k];
        rxn.varT = true;
        rxn.mu = vEa[0];
        rxn.energy = vEa[1];
        rxn.rate = vEa[0] * Math.pow(2.718281828459045, -vEa[1] / (temp || global.GA.Model.DEFAULT_TEMP));
      } else {
        rxn.rate = rates[k];
      }
      reactions.push(rxn);
    }

    return new global.GA.Model.Network(
      species, counts, reactions, tMax, tStep,
      temp === null ? global.GA.Model.DEFAULT_TEMP : temp, hrate);
  }

  global.GA = global.GA || {};
  global.GA.Parser = { parseInput: parseInput, InputError: InputError };
})(typeof window !== 'undefined' ? window : globalThis);
