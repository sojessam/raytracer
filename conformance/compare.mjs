#!/usr/bin/env node
// Compares an image with its expected image, as RFC 07 says.
// Usage: node conformance/compare.mjs <expected.png> <image.png> [--exact]
// Exit status: 0 PASS, 1 FAIL, 2 when a file can't be read or decoded.
// Node.js 20 or later, no dependency, no network.

import { readFileSync } from 'node:fs';
import { inflateSync } from 'node:zlib';

// The limits of RFC 07, section 7.3, in percent. `null`: not measured yet
// (section 7.5), so the rule isn't applied.
const LIMITS = { T: 1, P_image: null, P_cell: null, Q: null };
// A scene marked exact: no pixel may differ.
const EXACT = { T: 0, P_image: 0, P_cell: 0, Q: 0 };
const CELL = 32;

class DecodeError extends Error {}

// The RGB bytes of an 8-bit, non-interlaced PNG, gray or colour, with or
// without alpha: { width, height, rgb }. The alpha channel is dropped.
function decodePng(path) {
  const file = readFileSync(path);
  if (!file.subarray(0, 8).equals(Buffer.from([137, 80, 78, 71, 13, 10, 26, 10]))) {
    throw new DecodeError('not a PNG');
  }
  let header;
  const data = [];
  for (let at = 8; at + 8 <= file.length; ) {
    const length = file.readUInt32BE(at);
    const type = file.toString('latin1', at + 4, at + 8);
    const chunk = file.subarray(at + 8, at + 8 + length);
    if (type === 'IHDR') header = chunk;
    if (type === 'IDAT') data.push(chunk);
    if (type === 'IEND') break;
    at += 12 + length;
  }
  if (!header || data.length === 0) throw new DecodeError('no IHDR or IDAT chunk');
  const width = header.readUInt32BE(0);
  const height = header.readUInt32BE(4);
  const [depth, colourType, , , interlace] = header.subarray(8, 13);
  const channels = { 0: 1, 2: 3, 4: 2, 6: 4 }[colourType];
  if (depth !== 8 || !channels || interlace !== 0) {
    throw new DecodeError(`unsupported PNG: ${depth} bits, colour type ${colourType}, interlace ${interlace}`);
  }

  const raw = inflateSync(Buffer.concat(data));
  const stride = width * channels;
  if (raw.length < height * (stride + 1)) throw new DecodeError('truncated image data');
  const pixels = Buffer.alloc(height * stride);
  for (let y = 0; y < height; y++) {
    const filter = raw[y * (stride + 1)];
    const line = raw.subarray(y * (stride + 1) + 1, (y + 1) * (stride + 1));
    for (let x = 0; x < stride; x++) {
      const a = x >= channels ? pixels[y * stride + x - channels] : 0;
      const b = y > 0 ? pixels[(y - 1) * stride + x] : 0;
      const c = x >= channels && y > 0 ? pixels[(y - 1) * stride + x - channels] : 0;
      const p = a + b - c;
      const paeth = Math.abs(p - a) <= Math.abs(p - b) && Math.abs(p - a) <= Math.abs(p - c) ? a
        : Math.abs(p - b) <= Math.abs(p - c) ? b : c;
      const predictor = [0, a, b, (a + b) >> 1, paeth][filter];
      if (predictor === undefined) throw new DecodeError(`unknown filter ${filter}`);
      pixels[y * stride + x] = line[x] + predictor;
    }
  }

  const rgb = Buffer.alloc(width * height * 3);
  for (let i = 0; i < width * height; i++) {
    for (let k = 0; k < 3; k++) {
      rgb[i * 3 + k] = pixels[i * channels + (channels < 3 ? 0 : k)];
    }
  }
  return { width, height, rgb };
}

const share = (count, total) => (100 * count) / total;
const percent = (value) => `${value.toFixed(3)}%`;

// The three most frequent colours of the expected image, and how many of
// their pixels are exactly equal in the image.
function frequentColours(expected, image) {
  const counts = new Map();
  for (let i = 0; i < expected.rgb.length; i += 3) {
    const colour = expected.rgb.readUIntBE(i, 3);
    const [seen, equal] = counts.get(colour) ?? [0, 0];
    counts.set(colour, [seen + 1, equal + (image.rgb.readUIntBE(i, 3) === colour ? 1 : 0)]);
  }
  return [...counts].sort(([c1, [n1]], [c2, [n2]]) => n2 - n1 || c1 - c2).slice(0, 3);
}

// Pixels that differ, pixels that mismatch by more than T, the largest
// difference in one channel, and the worst cell of the fixed 32 × 32 grid.
function measure(expected, image, T) {
  const { width, height } = expected;
  const columns = Math.ceil(width / CELL);
  const cellMismatch = new Array(columns * Math.ceil(height / CELL)).fill(0);
  let differ = 0;
  let mismatch = 0;
  let maxDifference = 0;
  for (let y = 0; y < height; y++) {
    for (let x = 0; x < width; x++) {
      const i = (y * width + x) * 3;
      let largest = 0;
      for (let k = 0; k < 3; k++) largest = Math.max(largest, Math.abs(expected.rgb[i + k] - image.rgb[i + k]));
      maxDifference = Math.max(maxDifference, largest);
      if (largest > 0) differ++;
      if (largest > T) {
        mismatch++;
        cellMismatch[Math.floor(y / CELL) * columns + Math.floor(x / CELL)]++;
      }
    }
  }
  // A cell's share counts the pixels it has: edge cells may be smaller.
  let worst = { column: 0, row: 0, share: -1 };
  cellMismatch.forEach((count, index) => {
    const column = index % columns;
    const row = Math.floor(index / columns);
    const pixels = (Math.min(CELL, width - column * CELL)) * (Math.min(CELL, height - row * CELL));
    if (share(count, pixels) > worst.share) worst = { column, row, share: share(count, pixels) };
  });
  return { differ, mismatch, maxDifference, worst };
}

function compare(expectedPath, imagePath, exact) {
  const limits = exact ? EXACT : LIMITS;
  const expected = decodePng(expectedPath);
  const image = decodePng(imagePath);
  if (image.width !== expected.width || image.height !== expected.height) {
    console.log(`size mismatch ${expected.width}x${expected.height} ${image.width}x${image.height}`);
    return 2;
  }
  console.log(`size ${expected.width}x${expected.height}`);
  for (const [colour, [seen, equal]] of frequentColours(expected, image)) {
    const bytes = [colour >> 16, (colour >> 8) & 255, colour & 255].join(',');
    console.log(`colour ${bytes}  expected ${seen}  equal ${equal}`);
  }

  const total = expected.width * expected.height;
  const { differ, mismatch, maxDifference, worst } = measure(expected, image, limits.T);
  console.log(`differ ${differ} ${percent(share(differ, total))}`);
  console.log(`mismatch ${mismatch} ${percent(share(mismatch, total))}`);
  console.log(`max channel difference ${maxDifference}`);
  console.log(`worst cell ${worst.column},${worst.row} ${percent(worst.share)}`);

  const within = (value, limit) => limit === null || value <= limit;
  if (!within(share(mismatch, total), limits.P_image)) return 3;
  if (!within(worst.share, limits.P_cell)) return 4;
  if (!within(share(differ, total), limits.Q)) return 5;
  return 0;
}

const args = process.argv.slice(2);
const exact = args.includes('--exact');
const files = args.filter((arg) => arg !== '--exact');
if (files.length !== 2) {
  console.error('Usage: node conformance/compare.mjs <expected.png> <image.png> [--exact]');
  process.exit(2);
}
try {
  const failed = compare(files[0], files[1], exact);
  console.log(failed ? `FAIL rule ${failed}` : 'PASS');
  process.exit(failed ? 1 : 0);
} catch (error) {
  // Rule 1: a file that can't be read or decoded.
  console.error(`${error instanceof DecodeError ? 'cannot decode' : 'cannot read'}: ${error.message}`);
  console.log('FAIL rule 1');
  process.exit(2);
}
