const { lprss } = require('./build/notations/lprss');
const { kpHydra } = require('./build/notations/kp_hydra');
const { pssHydra } = require('./build/notations/pss_hydra');
const J=(x)=>JSON.stringify(x);
const line=(t)=>console.log('\n=== '+t+' ===');

function seqToHydra(a){let out='',d=0;for(const v of a){while(d>=v){out+=')';d--;}out+='(';d=v;}while(d>0){out+=')';d--;}return out;}

// 构造测试集合
const L=['0','1','1,1','1,2','1,2,3','1,3','1,3,3','1,3,4','1,4,6,6','1,2,2','1,5','1,10','1,1,2'];
const K=['0','()','()()','(())','((()))','(()())','(((())))','((()()))','(())()','((()))(())','()((()))'];
const P=['0','0()','0()0()','0(1())','0(1(2()))','0(1(2(3())))','0(0())','0(1()1())','0(1()0())',
         '0(1(2(1())0()))','0(1(1()))0()','0(1(1(1())))','0(1(2()))0()'];

function orderCheck(name,obj,S){
  let irref=0, asym=0, trans=0, total=0; const bad=[];
  for(const a of S){
    if(obj.less(a,a)){irref++; bad.push('自反:'+J(a));}
    for(const b of S){
      if(a===b)continue;
      const ab=obj.less(a,b), ba=obj.less(b,a);
      if(ab&&ba){asym++; bad.push('双向:'+J(a)+','+J(b));}
      if(!ab&&!ba){total++; bad.push('不可比:'+J(a)+','+J(b));}
      for(const c of S){ if(ab&&obj.less(b,c)&&!obj.less(a,c)){trans++; bad.push('传递:'+J(a)+','+J(b)+','+J(c));} }
    }
  }
  console.log(` ${name}: 自反违反=${irref} 双向=${asym} 不可比=${total} 传递违反=${trans}`);
  bad.slice(0,8).forEach(x=>console.log('   ',x));
}
line('less 的序性质（在标准式样本集合上）');
orderCheck('LPrSS',lprss,L);
orderCheck('KP Hydra',kpHydra,K);
orderCheck('PSS Hydra',pssHydra,P);

line('PSS Hydra: less 与「树元素值序列字典序」对拍');
// 把森林串展平成先序 label 序列（粗略），对比数值字典序
function flat(s){const out=[];let num='';for(const c of s){if(c>='0'&&c<='9')num+=c;else{if(num!==''){out.push(Number(num));num='';}}}return out;}
function arrLess(A,B){let i=0;for(;;){if(B.length===i)return false;if(A.length===i)return true;if(A[i]<B[i])return true;if(A[i]>B[i])return false;i++;}}
let mis=0;
for(const a of P)for(const b of P){const g=pssHydra.less(a,b),r=arrLess(flat(a),flat(b));if(g!==r){mis++;if(mis<=10)console.log('  不一致',J(a),flat(a),J(b),flat(b),'got=',g,'ref=',r);}}
console.log(' 对数:',P.length*P.length,'不一致:',mis);

line('三记号: fsLimit(a) 与 typeOf 一致性');
for(const [name,obj] of [['LPrSS',lprss],['KP Hydra',kpHydra],['PSS Hydra',pssHydra]]){
  console.log(' '+name+':', [0,1,2,3].map(a=>`a=${a}:${J(obj.fsLimit(a))} type=${obj.typeOf(obj.fsLimit(a))}`).join(' | '));
}
