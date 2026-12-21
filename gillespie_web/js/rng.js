/* Seeded pseudo-random number generator.
 *
 * Faithful JavaScript port of CPython's `random.Random` (MT19937).  Using the
 * same generator, seeding convention and 53-bit output conversion means a
 * simulation started with the same seed produces exactly the same trajectory
 * in the browser as the original Python program.
 */
(function (global) {
  'use strict';

  var N = 624;
  var M = 397;
  var MATRIX_A = 0x9908b0df;
  var UPPER_MASK = 0x80000000;
  var LOWER_MASK = 0x7fffffff;

  function MT19937(seed) {
    this.mt = new Uint32Array(N);
    this.index = N;
    if (seed !== undefined && seed !== null && seed !== '') {
      this.seed(seed);
    } else {
      // Python's random.Random() with no seed uses OS entropy; browsers can
      // do the same without a server.
      var key = new Uint32Array(4);
      if (global.crypto && global.crypto.getRandomValues) {
        global.crypto.getRandomValues(key);
      } else {
        for (var i = 0; i < 4; i++) {
          key[i] = Math.floor(Math.random() * 0x100000000);
        }
      }
      this.initByArray(Array.prototype.slice.call(key));
    }
  }

  MT19937.prototype.initGenrand = function (s) {
    this.mt[0] = s >>> 0;
    for (var i = 1; i < N; i++) {
      var prev = this.mt[i - 1];
      this.mt[i] = (Math.imul(1812433253, (prev ^ (prev >>> 30)) >>> 0) + i) >>> 0;
    }
    this.index = N;
  };

  MT19937.prototype.initByArray = function (key) {
    this.initGenrand(19650218);
    var i = 1;
    var j = 0;
    var k = Math.max(N, key.length);
    for (; k; k--) {
      var prev = this.mt[i - 1];
      var mixed = Math.imul((prev ^ (prev >>> 30)) >>> 0, 1664525) >>> 0;
      this.mt[i] = ((this.mt[i] ^ mixed) + key[j] + j) >>> 0;
      i++;
      j++;
      if (i >= N) { this.mt[0] = this.mt[N - 1]; i = 1; }
      if (j >= key.length) { j = 0; }
    }
    for (k = N - 1; k; k--) {
      var p = this.mt[i - 1];
      var m2 = Math.imul((p ^ (p >>> 30)) >>> 0, 1566083941) >>> 0;
      this.mt[i] = ((this.mt[i] ^ m2) - i) >>> 0;
      i++;
      if (i >= N) { this.mt[0] = this.mt[N - 1]; i = 1; }
    }
    this.mt[0] = 0x80000000;
  };

  /* Python seeds integers by splitting abs(seed) into 32-bit little-endian
   * words and running init_by_array.  Non-integer seeds are hashed (the GUI
   * and CLI only ever use integer seeds). */
  MT19937.prototype.seed = function (value) {
    var big;
    if (typeof value === 'bigint') {
      big = value < 0n ? -value : value;
    } else {
      var text = String(value).trim();
      if (/^[+-]?\d+$/.test(text)) {
        big = BigInt(text);
        if (big < 0n) { big = -big; }
      } else {
        // FNV-1a fallback for textual seeds.
        var h = 2166136261;
        for (var c = 0; c < text.length; c++) {
          h ^= text.charCodeAt(c);
          h = Math.imul(h, 16777619) >>> 0;
        }
        big = BigInt(h);
      }
    }
    var key;
    if (big === 0n) {
      key = [0];
    } else {
      var bits = big.toString(2).length;
      var words = Math.ceil(bits / 32);
      key = [];
      for (var i = 0; i < words; i++) {
        key.push(Number((big >> BigInt(32 * i)) & 0xffffffffn));
      }
    }
    this.initByArray(key);
    return this;
  };

  MT19937.prototype.genrandUint32 = function () {
    var mt = this.mt;
    var y;
    if (this.index >= N) {
      var kk = 0;
      for (; kk < N - M; kk++) {
        y = (mt[kk] & UPPER_MASK) | (mt[kk + 1] & LOWER_MASK);
        mt[kk] = (mt[kk + M] ^ (y >>> 1) ^ ((y & 1) ? MATRIX_A : 0)) >>> 0;
      }
      for (; kk < N - 1; kk++) {
        y = (mt[kk] & UPPER_MASK) | (mt[kk + 1] & LOWER_MASK);
        mt[kk] = (mt[kk + (M - N)] ^ (y >>> 1) ^ ((y & 1) ? MATRIX_A : 0)) >>> 0;
      }
      y = (mt[N - 1] & UPPER_MASK) | (mt[0] & LOWER_MASK);
      mt[N - 1] = (mt[M - 1] ^ (y >>> 1) ^ ((y & 1) ? MATRIX_A : 0)) >>> 0;
      this.index = 0;
    }
    y = mt[this.index++];
    y ^= (y >>> 11);
    y ^= (y << 7) & 0x9d2c5680;
    y ^= (y << 15) & 0xefc60000;
    y ^= (y >>> 18);
    return y >>> 0;
  };

  /* Same 53-bit conversion as CPython's random.random(). */
  MT19937.prototype.random = function () {
    var a = this.genrandUint32() >>> 5;
    var b = this.genrandUint32() >>> 6;
    return (a * 67108864.0 + b) * (1.0 / 9007199254740992.0);
  };

  global.GA = global.GA || {};
  global.GA.RNG = MT19937;
})(typeof window !== 'undefined' ? window : globalThis);
