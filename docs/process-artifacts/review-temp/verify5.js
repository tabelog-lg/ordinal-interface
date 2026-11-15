const { lprss } = require('./build/notations/lprss');
const { kpHydra } = require('./build/notations/kp_hydra');
const { pssHydra } = require('./build/notations/pss_hydra');
const line = (t) => console.log('\n=== ' + t + ' ===');
const J = (x) => JSON.stringify(x);

function hydraToSeq(s) { const out=[]; let d=0; for (const c of s){ if(c==='('){d++;out.push(d);} else if(c===')')d--; } return out; }
function seqToHydra(a) { let out='',d=0; for(const v of a){ while(d>=v){out+=')';d--;} out+='(';d=v; } while(d>0){out+=')';d--;} return out; }
function refLprss(t,a){
  if(a.length===0)return [];
  const L=a[a.length-1]; let k=-1;
  for(let i=a.length-2;i>=0;i--)if(a[i]<L){k=i;break;}
  if(k<0)return a.slice();
  const G=a.slice(0,k),B=a.slice(k,a.length-1),d=L-a[k]-1,out=G.slice();
  for(let m=0;m<t;m++)for(const v of B)out.push(v+m*d);
  return out;
}
const refPrssHydra=(t,seq)=>seqToHydra(refLprss(t,seq));

line('2-fix. KP Hydra: 仅对极限表达式(type=3)做差分');
let ok=0,bad=0,succBad=0;
const kpSamples=['()','(())','((()))','(()())','(((())))','((()()))','((()))(())','(((())))(()()())','()()','(())()','()((()))'];
for(let i=0;i<120;i++){
  const n=1+Math.floor(Math.random()*9); const a=[1]; let d=1;
  for(let j=1;j<n;j++){ const r=Math.random(); if(r<0.5&&d<9)d++; else if(d>1)d-=1+Math.floor(Math.random()*Math.min(d-1,2)); a.push(d); }
  kpSamples.push(seqToHydra(a));
}
for(const s of kpSamples){
  const seq=hydraToSeq(s), isLimit=kpHydra.typeOf(s)==='3';
  for(let n=0;n<=5;n++){
    let got; try{got=kpHydra.fs(n,s);}catch(e){got='ERR';}
    if(isLimit){ if(got===refPrssHydra(n+1,seq))ok++; else {bad++; if(bad<=5)console.log('  极限式不一致:',J(s),J(seq),'n=',n,J(got),J(refPrssHydra(n+1,seq)));} }
    else { if(got!==refPrssHydra(n+1,seq))succBad++; }
  }
}
console.log('极限表达式样本 fs(n)==S[n+1]:',ok,'不一致:',bad);
console.log('零/后继表达式 fs(n) 与参考不符次数(协议误用路径):',succBad);

// ---------- PSS Hydra: 森林解析 + Wiki 合法性 ----------
line('3-fix. PSS Hydra: 森林合法性（多并列根 + 子 label ≤ 父 label+1）');
function parseForest(s){
  let pos=0;
  function one(){
    let num=''; while(pos<s.length&&s[pos]>='0'&&s[pos]<='9')num+=s[pos++];
    if(pos>=s.length||s[pos]!=='(')throw new Error('缺少( @'+pos);
    pos++; const kids=[];
    while(pos<s.length&&s[pos]!==')')kids.push(one());
    if(pos>=s.length||s[pos]!==')')throw new Error('缺少) @'+pos);
    pos++; return {v:Number(num),kids};
  }
  const roots=[]; while(pos<s.length)roots.push(one());
  return roots;
}
function renderNode(t){return String(t.v)+'('+t.kids.map(renderNode).join('')+')';}
function renderForest(rs){return rs.map(renderNode).join('');}
function pssLegal(s){
  try{
    const rs=parseForest(s);
    if(renderForest(rs)!==s)return false;
    // 根必须 label 0；任意节点的子 label ≤ 父 label+1
    for(const r of rs){ if(r.v!==0)return false; }
    const chk=(t)=>{ for(const k of t.kids){ if(k.v>t.v+1)return false; if(!chk(k))return false; } return true; };
    return rs.every(chk);
  }catch(e){return false;}
}
const cases=['0()','0(1())','0(1(2()))','0(1(2(3())))','0(0())','0(2())','0(1()1())','0(1()0())',
 '0(1(2(1())0()))','0(1(1()))0()','0(1()2())','0()0()','0(1(1(1())))','0(1(2()))0()','0(3())','0(1()3())'];
for(const s of cases){
  const isL=pssLegal(s); const row=[];
  for(let n=0;n<=3;n++){ let r; try{r=pssHydra.fs(n,s);}catch(e){r='ERR';} row.push(`n=${n}:${J(r)}${pssLegal(r)?'':'[非法]'} `); }
  console.log(` ${J(s).padEnd(22)} 合法=${isL} type=${pssHydra.typeOf(s)} pred=${J(pssHydra.pred(s))}\n    ${row.join('\n    ')}`);
}

line('3-fix-b. PSS Hydra: 合法式上 fs 是否保持合法 / less 单调');
let legalIn=0,legalOut=0,monoBad=0;
for(const s of cases.filter(pssLegal)){
  legalIn++;
  for(let n=0;n<=3;n++){ const r=pssHydra.fs(n,s); if(pssLegal(r))legalOut++; }
  const mono=[0,1,2].map(n=>pssHydra.less(pssHydra.fs(n,s),pssHydra.fs(n+1,s)));
  if(mono.some(x=>!x))monoBad++;
  console.log(` ${J(s).padEnd(22)} type=${pssHydra.typeOf(s)} less(fs(n),fs(n+1))=${J(mono)} less(fs(2),s)=${pssHydra.less(pssHydra.fs(2,s),s)}`);
}
console.log('合法输入:',legalIn,'合法输出次数:',legalOut,'/ 4*',legalIn,' less 非单调的表达式:',monoBad);

line('3-fix-c. PSS Hydra: Wiki 例2/例3 的 n+1 偏移（生成式对照）');
// 例2: P="0(1(2(1())0()))", Wiki P[t] = "0(" + "1(2(1()))".repeat(t) + ")"
const P2='0(1(2(1())0()))';
const ref2=(t)=>'0('+'1(2(1()))'.repeat(t)+')';
for(let n=0;n<=4;n++){
  const got=pssHydra.fs(n,P2);
  console.log(` 例2 n=${n}: ${J(got)}  P[n+1]=${J(ref2(n+1))}  ${got===ref2(n+1)?'✓':'✗'}`);
}
// 例3: P="0(1()1())"; 实现 fs(n) 的递推：fs(0)="0(1())", fs(n+1) 把最内层 "1()" 换成 "0(1())"
const P3='0(1()1())';
const ref3=(t)=>{ // t 层嵌套：0(1() ... 0(1()) ...)
  let r='0(1())';
  for(let k=1;k<t;k++){ // 把末尾的 "1()" 替换为 "0(<上一轮>)"
    r='0(1()'+r+')'; // 观察实现输出归纳
  }
  return r;
};
console.log(' 例3 实现序列:');
for(let n=0;n<=4;n++)console.log(`  n=${n}: ${J(pssHydra.fs(n,P3))}`);
console.log(' Wiki 例3 P[2] =',J('0(1()0(1()))'),'== 实现 fs(1)?',pssHydra.fs(1,P3)==='0(1()0(1()))');

line('4. LPrSS: pred/typeOf/fs 在零与后继上的行为');
for(const s of ['0','1','1,1','1,2','1,10','1,1,1','abc','1,-1','2,3']){
  console.log(` ${J(s).padEnd(10)} type=${lprss.typeOf(s)} pred=${J(lprss.pred(s))} fs(0)=${J(lprss.fs(0,s))} fs(1)=${J(lprss.fs(1,s))}`);
}
line('4b. KP Hydra: pred/typeOf/fs 在零与后继上的行为');
for(const s of ['0','()','()()','(())','(())()','(()','0']){
  console.log(` ${J(s).padEnd(10)} type=${kpHydra.typeOf(s)} pred=${J(kpHydra.pred(s))} fs(0)=${J(kpHydra.fs(0,s))}`);
}
line('4c. PSS Hydra: pred/typeOf 在零与后继上的行为');
for(const s of ['0','0()','0()0()','0(1(1()))0()','0(1())']){
  console.log(` ${J(s).padEnd(18)} type=${pssHydra.typeOf(s)} pred=${J(pssHydra.pred(s))} fs(0)=${J(pssHydra.fs(0,s))}`);
}
