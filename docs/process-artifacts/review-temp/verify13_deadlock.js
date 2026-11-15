const { execFileSync } = require('child_process');
const J = JSON.stringify;
const mods = {
  RCS: ['residue_class', 'residueClass'],
  CpS: ['coprime', 'coprime'],
  LELS: ['lels', 'lels'],
};
function call(tag, expr) {
  const [file, exp] = mods[tag];
  const code = `const o=require(${J('/data/workspace/build/notations/' + file)}).${exp}; process.stdout.write(String(${expr}));`;
  try {
    return execFileSync(process.execPath, ['-e', code], { timeout: 2500, encoding: 'utf8' });
  } catch (e) {
    return `<NO-RETURN code=${e.code || e.status || '?'} ${String(e.message).slice(0, 70)}>`;
  }
}
console.log('=== 死循环 / 无返回专项（每个调用独立子进程，2.5s 超时） ===\n');
for (const tag of ['RCS', 'CpS']) {
  console.log('-- ' + tag + ' --');
  for (const s of ['0,2,4', '2,4,8', '0,2', '0,2,6', '1,0,2', '1,-1,2', '0', '', 'abc', '2,3', '1,6,10,15']) {
    const a = call(tag, `o.fs(1, ${J(s)})`);
    const b = call(tag, `o.fs(2, ${J(s)})`);
    console.log(` ${J(s).padEnd(14)} fs(1)=${J(a)}  fs(2)=${J(b)}`);
  }
}
console.log('\n-- LELS --');
for (const s of ['(0)', '(0)(0)', '(0,0)(0,0)', 'abc', '', '(2)(1)', '(0)(1)', '(0,0)(0,1)', '(0,0)(1,1)(2,0)', '(0,0)(1,1)(2,1)', '(0,0,0)(1,1,1)(2,2,0)']) {
  const a = call('LELS', `o.fs(1, ${J(s)})`);
  const t = call('LELS', `o.typeOf(${J(s)})`);
  console.log(` ${J(s).padEnd(26)} type=${J(t)} fs(1)=${J(a)}`);
}
