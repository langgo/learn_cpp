const {test}=require('node:test');
const assert=require('node:assert/strict');
const fs=require('node:fs');
const path=require('node:path');
const read=name=>JSON.parse(fs.readFileSync(path.join(__dirname,'../validation',name),'utf8'));

test('当前覆盖计划使用Skill五阶段默认条件，不继承旧成绩或连续门槛',()=>{
 const state=read('coverage-staged.json'),plan=read('coverage-plan.json');
 assert.equal(state.acceptanceMode,'staged');assert.equal(state.historicalScoresImported,false);
 assert.equal(state.totalQuestions,1500);
 assert.deepEqual(plan.stages.map(s=>[s.questionsPerSet,s.sets,s.minRatio]),[[100,5,0],[80,5,.2],[60,5,.4],[40,5,.6],[20,5,.8]]);
 assert.equal(plan.domains.length,8);
 for(const stage of plan.stages){
  assert.deepEqual(Object.keys(stage.domainSlots),plan.domains.map(d=>d.name));
  assert.ok(Object.values(stage.domainSlots).every(n=>Number.isInteger(n)&&n>0));
  assert.equal(Object.values(stage.domainSlots).reduce((a,b)=>a+b,0),stage.questionsPerSet);
 }
 assert.ok(!('required_streak' in state)&&!('passing_score' in state));
 if(!state.results.length){
  assert.equal(state.stageGatePassed,false);assert.equal(state.releaseGatePassed,false);assert.equal(state.deliveryComplete,false);
  assert.ok(state.stages.every(s=>s.score===null&&s.ratio===null&&s.settledSets===0));
 }
});

test('历史技术证据和质量发现不含旧判分字段，也不计入五阶段验收',()=>{
 const technical=read('release-2026-12-18.json'),quality=read('quality-review.json'),structural=read('reviews.json');
 for(const key of ['coverage','independentTasks'])assert.ok(!(key in technical),key);
 assert.equal(quality.countsTowardCurrentAcceptance,false);assert.equal(structural.countsTowardCurrentAcceptance,false);
 function visit(value){
  if(Array.isArray(value))return value.forEach(visit);
  if(value&&typeof value==='object')for(const [key,item] of Object.entries(value)){
   assert.ok(!['scores','score','allAtLeastNine'].includes(key),key);visit(item);
  }
 }
 visit(quality);
 for(const name of ['README.md','VERIFICATION.md','REACCEPTANCE.md','ITERATION.md']){
  const text=fs.readFileSync(path.join(__dirname,'..',name),'utf8');
  assert.doesNotMatch(text,/第\s*1(?:59|69|70|71|72|73)\s*轮|连续\s*[三3五5]\s*轮.*(?:九|9|满分)/,name);
 }
});
