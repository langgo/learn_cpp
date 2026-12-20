const {test}=require('node:test'),assert=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path'),vm=require('node:vm');
function module(name){const c={};vm.runInNewContext(fs.readFileSync(path.join(__dirname,'../'+name),'utf8'),c);return c;}
const course={chapters:[{lessons:[{id:'one'},{id:'two'},{id:'three'}]}],learningPaths:[{id:'core',title:'主线',description:'按顺序',lessonIds:['three','one']}]};
test('课节号和网页地址由完整目录的章和节生成', () => {
 const {CppLearning}=module('learning.js');
 const first=CppLearning.lessonAddress(36,0), fifth=CppLearning.lessonAddress(17,4);
 assert.equal(first.number,'ch37-01');
 assert.equal(first.hash,'#ch37-01');
 assert.equal(fifth.hash,'#ch18-05');
 assert.equal(CppLearning.lessonAddress(0,9).number,'ch01-10');
});
test('所选路线决定顺序和进度，未选路线的知识点仍能直接访问',()=>{
 const {CppLearning}=module('learning.js');assert.equal(CppLearning.next(course,'core','three'),'one');assert.equal(CppLearning.previous(course,'core','one'),'three');assert.equal(CppLearning.next(course,'core','two'),'three');assert.equal(CppLearning.firstPending(course,'core',new Set(['three'])),'one');assert.equal(CppLearning.progress(course,'core',new Set(['three','two'])).completed,1);
});
test('导入合并保留现有个人代码，拒绝错误结构并过滤未知ID',()=>{
 const {CppStudy}=module('study-state.js'),lessons=[{id:'one',quiz:{options:['a','b']},quizRevision:2},{id:'two',quiz:{options:['a','b']}}];
 const decoded=CppStudy.decode({version:1,state:{completed:['one','unknown'],drafts:{one:{code:'imported',stdin:'input'},two:{code:'second',stdin:''},unknown:{code:'ignored'}},answers:{one:0,two:1}}},lessons);
 assert.equal(decoded.state.completed.length,1);assert.ok(!decoded.state.drafts.unknown);assert.ok(!decoded.state.answers.one);assert.equal(decoded.state.answers.two,1);
 const merged=CppStudy.merge({completed:['two'],drafts:{one:{code:'my notes',stdin:'mine'}}},decoded.state);assert.equal(merged.drafts.one.code,'my notes');assert.equal(merged.drafts.two.code,'second');assert.equal(merged.completed.length,2);assert.throws(()=>CppStudy.decode({state:{drafts:'bad'}},lessons),/草稿/);
 for(const header of [{kind:false,version:1},{kind:'cpp26-learning-backup',version:0}])assert.throws(()=>CppStudy.decode({...header,state:{completed:[]}},lessons),/支持/);
});
test('两个标签页分别写草稿、标准输入和进度时互不覆盖', () => {
 const {CppStudy}=module('study-state.js');
 const entries=new Map([['course',JSON.stringify({drafts:{one:{code:'old',stdin:'old input'}}})]]);
 const storage={get length(){return entries.size;},key:index=>[...entries.keys()][index],getItem:key=>entries.get(key)??null,setItem:(key,value)=>entries.set(key,value)};
 const lessons=[{id:'one',code:'preset',stdin:''},{id:'two',code:'other',stdin:''}];
 const a=CppStudy.createStore(storage,'course',lessons),b=CppStudy.createStore(storage,'course',lessons);
 assert.equal(b.read().drafts.one.code,'old');
 a.write({draftCode:{one:'edited'}});
 b.write({draftInput:{one:'input'},completed:{two:true}});
 assert.equal(a.read().drafts.one.code,'edited');
 assert.equal(a.read().drafts.one.stdin,'input');
 assert.equal(a.read().completed.join(','),'two');
 a.write({draftCode:{one:null}});
 assert.equal(b.read().drafts.one.code,'preset');
 assert.equal(b.read().drafts.one.stdin,'input');
});
test('本机过期答案不会挡住可导入的新版本答案', () => {
 const {CppStudy}=module('study-state.js');
 const lessons=[{id:'one',quiz:{options:['x','y']},quizRevision:3}];
 const local={answers:{one:{revision:2,choice:0}}},incoming={answers:{one:{revision:3,choice:1}}};
 assert.equal(CppStudy.merge(local,incoming,lessons).answers.one.choice,1);
});
test('挑战只认可成功且完整的实际输出，取消时不继续后续用例',async()=>{
 const {CppChallenges}=module('challenges.js');const source={cases:[{label:'one',stdin:'1',output:'2'},{label:'two',stdin:'2',output:'3'}]};let calls=0;
 const result=await CppChallenges.verify(source,async()=>{calls++;return {status:'success',output:calls===1?'2':'wrong',timedOut:false,truncated:false};});assert.equal(result.passed,1);assert.equal(result.results[1].passed,false);
 const controller=new AbortController();await assert.rejects(CppChallenges.verify(source,async()=>{controller.abort();return {status:'success',output:'2'};},{signal:controller.signal}),/取消/);
 assert.equal(CppChallenges.matches({status:'success',output:'2',truncated:true},'2'),false);
});

test('挑战遇到不完整响应停止，不继续请求或误计通过', async () => {
 const {CppChallenges}=module('challenges.js');let calls=0;
 const result=await CppChallenges.verify({cases:[{label:'one',output:'42'},{label:'two',output:'42'}]},async()=>{calls++;return {status:'incomplete',output:'42',diagnostics:'响应格式无效'};});
 assert.equal(calls,1);assert.equal(result.passed,0);assert.equal(result.total,2);
 assert.equal(result.results[0].diagnostics,'响应格式无效');
});
