// Reproducible property checks against the actual game embedded in index.html.
const assert = require('node:assert/strict');
const fs = require('node:fs');
const data = fs.readFileSync('index.html','utf8').match(/atob\('([^']+)'/)[1];
const moduleBytes = Buffer.from(data, 'base64');
const g = new WebAssembly.Instance(new WebAssembly.Module(moduleBytes),{env:Math}).exports;
let state = 123456;
function draw(n) {
  state = (Math.imul(1664525,state)+1013904223)>>>0;
  return Math.floor(state*n/4294967296);
}
const outcomes=new Set();
for(let seed=1;seed<=1000;seed++){
  const n=1+draw(14),angle=1+draw(89),speed=5+draw(96);
  g.init(seed);
  const result=g.fly(n,angle,speed);
  outcomes.add(result);
  const t=g.steps(),d=g.px(t);
  assert(t>0 && t<4096);
  assert.equal(g.px(0),0);
  assert.equal(g.py(0),6);
  for(let i=1;i<=t;i++){
    assert(g.px(i)>g.px(i-1));
    assert(Number.isFinite(g.py(i)));
  }
  if(d<n*15)assert.equal(result,2);
  else if(d>n*15+20)assert.equal(result,3);
  else assert(result===1 || result===4);
  g.init(seed);
  assert.equal(g.fly(n,angle,speed),result);
  assert.equal(g.steps(),t);
  assert.equal(g.px(t),d);
}
assert.deepEqual([...outcomes].sort(),[1,2,3,4]);
console.log('1000 generated jumps: OK');
