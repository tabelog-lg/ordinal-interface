const { zeroY } = require('./build/notations/zero_y_dbg');
const exprs = require('./samples.json');
const out = [];
for (const s of exprs) {
  global.__FB = [];
  let err = null;
  try { zeroY.fs(1, s); } catch (e) { err = e.message; }
  out.push({ s, layers: global.__FB, err });
}
console.log(JSON.stringify(out));
