/* Reaction network model — JavaScript port of gillespie/model.py. */
(function (global) {
  'use strict';

  var DEFAULT_TEMP = 298.0;
  var FACTORIAL = [1];
  for (var f = 1; f < 16; f++) { FACTORIAL[f] = FACTORIAL[f - 1] * f; }

  function Reaction(index, left, right, rate, mu, energy, varT, label) {
    this.index = index;
    this.left = left || [];
    this.right = right || [];
    this.rate = rate === undefined ? 1.0 : rate;
    this.mu = mu === undefined ? null : mu;
    this.energy = energy === undefined ? null : energy;
    this.varT = !!varT;
    this.label = label || '';
    this.frac = this.left.some(function (term) {
      return !Number.isInteger(term[1]);
    });
  }

  Reaction.prototype.rateConstant = function (temp) {
    if (this.varT && this.mu !== null) {
      return this.mu * Math.exp(-this.energy / temp);
    }
    return this.rate;
  };

  Reaction.prototype._factor = function (xi, c) {
    if (xi < c) { return 0.0; }  // not enough material -> impossible
    if (this.frac) { return Math.pow(xi, c); }
    var num = 1.0;
    for (var k = 0; k < Math.trunc(c); k++) { num *= xi - k; }
    return num / FACTORIAL[Math.trunc(c)];
  };

  /* Propensity a_j: mass-action (falling factorial / c!) for integer
   * coefficients, power law x^c for fractional ones. */
  Reaction.prototype.propensity = function (x, temp) {
    var a = this.rateConstant(temp);
    for (var i = 0; i < this.left.length; i++) {
      var sp = this.left[i][0];
      var coeff = this.left[i][1];
      if (coeff === 0) { continue; }
      a *= this._factor(x[sp], coeff);
    }
    return a;
  };

  Reaction.prototype.affectsSpecies = function () {
    var s = new Set();
    this.left.forEach(function (t) { s.add(t[0]); });
    this.right.forEach(function (t) { s.add(t[0]); });
    return s;
  };

  Reaction.prototype.dependsSpecies = function () {
    var s = new Set();
    this.left.forEach(function (t) { s.add(t[0]); });
    return s;
  };

  /* Fire the reaction on state vector x in place. */
  Reaction.prototype.apply = function (x) {
    for (var i = 0; i < this.left.length; i++) {
      var sp = this.left[i][0], c = this.left[i][1];
      if (c !== 0 && x[sp] < c) { return false; }
    }
    for (var j = 0; j < this.left.length; j++) {
      var s2 = this.left[j][0], c2 = this.left[j][1];
      x[s2] -= (c2 === 0 ? 1 : c2);
    }
    for (var k = 0; k < this.right.length; k++) {
      x[this.right[k][0]] += this.right[k][1];
    }
    return true;
  };

  Reaction.prototype.toString = function () {
    return this.label || 'reaction';
  };

  function Network(species, counts, reactions, tMax, tStep, temp, hrate) {
    this.species = species;
    this.counts = counts;
    this.reactions = reactions;
    this.tMax = tMax;
    this.tStep = tStep;
    this.temp = temp === undefined ? DEFAULT_TEMP : temp;
    this.hrate = hrate === undefined ? 0.0 : hrate;
  }

  Object.defineProperty(Network.prototype, 'nReactions', {
    get: function () { return this.reactions.length; }
  });
  Object.defineProperty(Network.prototype, 'nSpecies', {
    get: function () { return this.species.length; }
  });

  Network.prototype.tempAt = function (t) {
    return this.temp + this.hrate * t;
  };

  Network.prototype.propensities = function (x, temp) {
    return this.reactions.map(function (r) { return r.propensity(x, temp); });
  };

  Network.prototype.dependencyGraph = function () {
    var affects = this.reactions.map(function (r) { return r.affectsSpecies(); });
    var depends = this.reactions.map(function (r) { return r.dependsSpecies(); });
    var graph = [];
    for (var mu = 0; mu < this.nReactions; mu++) {
      var edges = [mu];
      for (var j = 0; j < this.nReactions; j++) {
        if (j !== mu) {
          var overlap = false;
          affects[mu].forEach(function (sp) {
            if (depends[j].has(sp)) { overlap = true; }
          });
          if (overlap) { edges.push(j); }
        }
      }
      graph.push(edges);
    }
    return graph;
  };

  Network.prototype.header = function () {
    return ['time', 'temp'].concat(this.species).join('\t');
  };

  Network.prototype.copyCounts = function () {
    return this.counts.slice();
  };

  /* Parse one side of a reaction: "2*A + B" / "0.5A" / "0" / "". */
  function parseSide(text, index, where) {
    var side = [];
    text = text.trim();
    if (!text || text === '0') { return side; }
    var num = '(?:\\d+(?:\\.\\d*)?|\\.\\d+)';
    var re = new RegExp('^(?:(' + num + ')\\s*\\*\\s*)?(?:(' + num + ')\\s*)?([A-Za-z_]\\w*)$');
    var terms = text.split('+');
    for (var i = 0; i < terms.length; i++) {
      var term = terms[i].trim();
      if (!term || term === '0') { continue; }
      var m = re.exec(term);
      if (!m) {
        throw new Error('cannot parse term "' + term + '" in ' + where);
      }
      var coeff = parseFloat(m[1] || m[2] || '1');
      if (Number.isInteger(coeff)) { /* keep exact integers */ }
      var name = m[3];
      if (!Object.prototype.hasOwnProperty.call(index, name)) {
        throw new Error('unknown species "' + name + '" in ' + where +
          ' (known species: ' + Object.keys(index).join(', ') + ')');
      }
      if (coeff <= 0) {
        throw new Error('non-positive stoichiometry ' + coeff + ' in ' + where);
      }
      side.push([index[name], coeff]);
    }
    return side;
  }

  function parseReaction(text, index, idx) {
    if (text.indexOf('->') === -1) {
      throw new Error('reaction #' + idx + ' "' + text + '" is missing \'->\'');
    }
    var parts = text.split('->');
    var leftTxt = parts.shift();
    var rightTxt = parts.join('->');
    var left = parseSide(leftTxt, index, 'reaction #' + idx + ' left side');
    var right = parseSide(rightTxt, index, 'reaction #' + idx + ' right side');
    return new Reaction(idx, left, right, 1.0, null, null, false, text.trim());
  }

  global.GA = global.GA || {};
  global.GA.Model = {
    DEFAULT_TEMP: DEFAULT_TEMP,
    Reaction: Reaction,
    Network: Network,
    parseSide: parseSide,
    parseReaction: parseReaction
  };
})(typeof window !== 'undefined' ? window : globalThis);
