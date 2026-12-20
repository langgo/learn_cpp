const {test}=require('node:test');
const assert=require('node:assert/strict');
const fs=require('node:fs');
const path=require('node:path');
const vm=require('node:vm');
const base=path.resolve(__dirname,'..');
const api=()=>import('../scripts/content.mjs');

test('正式内容源保留原知识点和代码，单文件源码可直接编辑',async()=>{
 const {loadCourse}=await api();const {course,errors}=loadCourse(base);
 assert.deepEqual(errors,[]);
 const context={};vm.runInNewContext(fs.readFileSync(path.join(base,'curriculum.js'),'utf8'),context);
 const original=context.CppCourse.chapters.flatMap(c=>c.lessons), current=new Map(course.chapters.flatMap(c=>c.lessons).map(l=>[l.id,l]));
 for(const lesson of original){assert.ok(current.has(lesson.id));assert.equal(current.get(lesson.id).code,lesson.code);assert.equal(current.get(lesson.id).stdin,lesson.stdin??'');assert.equal(current.get(lesson.id).expected.trimEnd(),lesson.expected.trimEnd());}
});

function fixture(){
 const root=path.join(base,'.agents/review-repair/build');fs.mkdirSync(root,{recursive:true});
 const dir=fs.mkdtempSync(path.join(root,'content-test-'));fs.mkdirSync(path.join(dir,'content/one/ch01-01'),{recursive:true});
 fs.copyFileSync(path.join(base,'source-focus.js'),path.join(dir,'source-focus.js'));
 fs.copyFileSync(path.join(base,'content/lesson.schema.json'),path.join(dir,'content/lesson.schema.json'));
 for(const schema of ['course.schema.json','chapter.schema.json'])fs.copyFileSync(path.join(base,'content',schema),path.join(dir,'content',schema));
 const source=path.join(base,'content/01-run-and-compile/ch01-01');
 for(const name of ['lesson.json','main.cpp','stdin.txt','expected.txt'])fs.copyFileSync(path.join(source,name),path.join(dir,'content/one/ch01-01',name));
 fs.writeFileSync(path.join(dir,'content/course.json'),JSON.stringify({title:'test',sections:[{id:'basics',title:'基础'}],chapters:['one'],learningPaths:[]}));
 fs.writeFileSync(path.join(dir,'content/one/chapter.json'),JSON.stringify({id:'ch01',title:'one',summary:'one',section:'basics',lessons:['ch01-01']}));
 return dir;
}
test('源文件错误报告具体字段，未知键和无效定位不能发布',async()=>{
 const {loadCourse}=await api(),dir=fixture();
 try{const file=path.join(dir,'content/one/ch01-01/lesson.json'),meta=JSON.parse(fs.readFileSync(file,'utf8'));meta.standrad=20;meta.steps[0].focus=['missing_statement'];fs.writeFileSync(file,JSON.stringify(meta));const {errors}=loadCourse(dir);assert.ok(errors.some(e=>e.includes('standrad')&&e.includes('lesson.json')));assert.ok(errors.some(e=>e.includes('focus')&&e.includes('ch01-01')));}finally{fs.rmSync(dir,{recursive:true,force:true});}
});
test('动手实验只允许定位到原例的唯一代码行', async () => {
 const { loadCourse } = await api();
 const dir = fixture();
 const guide = { focus:'std::cout <<', prediction:'猜输出', observation:'核对输出' };
 try {
  editMeta(dir, meta => { meta.experimentGuide = guide; });
  assert.deepEqual(loadCourse(dir).errors, []);
  for (const focus of ['missing_statement', 'int main() {\n    std::cout']) {
   editMeta(dir, meta => { meta.experimentGuide.focus = focus; });
   assert.ok(loadCourse(dir).errors.some(error => error.includes('experimentGuide.focus')));
  }
  const file = path.join(dir, 'content/one/ch01-01/main.cpp');
  fs.writeFileSync(file, fs.readFileSync(file, 'utf8').replace('\n}', '\n    std::cout << "second";\n}'));
  editMeta(dir, meta => { meta.experimentGuide = guide; });
  assert.ok(loadCourse(dir).errors.some(error => error.includes('experimentGuide.focus')));
 } finally { fs.rmSync(dir, { recursive:true, force:true }); }
});
test('缺失编辑schema和依赖循环会阻止发布',async()=>{
 const {loadCourse}=await api(),dir=fixture();
 try{fs.rmSync(path.join(dir,'content/lesson.schema.json'));assert.ok(loadCourse(dir).errors.some(e=>e.includes('lesson.schema.json')));}finally{fs.rmSync(dir,{recursive:true,force:true});}
 const cyclic=fixture();try{const file=path.join(cyclic,'content/one/ch01-01/lesson.json'),meta=JSON.parse(fs.readFileSync(file,'utf8'));meta.prerequisites=['ch01-01'];fs.writeFileSync(file,JSON.stringify(meta));assert.ok(loadCourse(cyclic).errors.some(e=>e.includes('依赖循环')));}finally{fs.rmSync(cyclic,{recursive:true,force:true});}
});
test('先修顺序错误在内容构建前报告', async () => {
 const {loadCourse}=await api(),dir=fixture();
 try {
  const chapterFile=path.join(dir,'content/one/chapter.json');
  const manifestFile=path.join(dir,'content/course.json');
  const laterId='ch01-02';
  const write=(file,value)=>fs.writeFileSync(file,JSON.stringify(value));
  const read=file=>JSON.parse(fs.readFileSync(file,'utf8'));
  const first=path.join(dir,'content/one/ch01-01');
  const later=path.join(dir,`content/one/${laterId}`);
  fs.cpSync(first,later,{recursive:true});
  const laterFile=path.join(later,'lesson.json');
  write(laterFile,{...read(laterFile),id:laterId,prerequisites:['ch01-01']});
  const chapter=read(chapterFile);
  write(chapterFile,{...chapter,lessons:[laterId,'ch01-01']});
  assert.ok(loadCourse(dir).errors.some(error=>error.includes('ch01-02/lesson.json.prerequisites')&&error.includes('需要先学习 ch01-01')));
  write(chapterFile,{...chapter,lessons:['ch01-01',laterId]});
  const manifest=read(manifestFile);
  const route={id:'library',title:'标准库实践',description:'专题路线',lessonIds:[laterId,'ch01-01']};
  const essentials={id:'essentials',title:'入门主线',description:'先修路线',lessonIds:['ch01-01']};
  write(manifestFile,{...manifest,learningPaths:[essentials,route]});
  assert.ok(loadCourse(dir).errors.some(error=>error.includes('learningPaths[1].lessonIds')&&error.includes('需要先学习 ch01-01')));
  write(manifestFile,{...manifest,learningPaths:[essentials,{...route,lessonIds:[laterId]}]});
  assert.deepEqual(loadCourse(dir).errors,[]);
 } finally { fs.rmSync(dir,{recursive:true,force:true}); }
});
test('重复知识点和越出内容目录的路径被拒绝',async()=>{
 const {loadCourse}=await api(),dir=fixture();
 try{const file=path.join(dir,'content/one/chapter.json'),chapter=JSON.parse(fs.readFileSync(file,'utf8'));chapter.lessons.push('ch01-01');fs.writeFileSync(file,JSON.stringify(chapter));assert.ok(loadCourse(dir).errors.some(e=>e.includes('重复')));const manifest=JSON.parse(fs.readFileSync(path.join(dir,'content/course.json'),'utf8'));manifest.chapters=['../outside'];fs.writeFileSync(path.join(dir,'content/course.json'),JSON.stringify(manifest));assert.ok(loadCourse(dir).errors.some(e=>e.includes('路径')));}finally{fs.rmSync(dir,{recursive:true,force:true});}
});
test('生成物确定且 --check 语义能识别未生成的内容修改',async()=>{
 const {loadCourse,renderCourse}=await api(),dir=fixture();
 try{let data=loadCourse(dir).course;const first=renderCourse(data,{});assert.equal(first.curriculum,renderCourse(data,{}).curriculum);const file=path.join(dir,'content/one/ch01-01/lesson.json'),meta=JSON.parse(fs.readFileSync(file,'utf8'));meta.title='人工修改标题';fs.writeFileSync(file,JSON.stringify(meta));data=loadCourse(dir).course;assert.notEqual(renderCourse(data,{}).curriculum,first.curriculum);}finally{fs.rmSync(dir,{recursive:true,force:true});}
});
test('大纲引用现行章和节的编号', async () => {
 const {loadCourse,renderCourse}=await api();
 const {course}=loadCourse(base);
 const {catalog}=renderCourse(course,{});
 const index=course.chapters.findIndex(chapter=>chapter.section==='coroutines');
 const first=course.chapters[index].lessons[0];
 const number=`ch${String(index+1).padStart(2,'0')}-01`;
 assert.ok(catalog.includes(`[${first.title}](index.html#${number}) · \`${number}\``));
 assert.equal((catalog.match(new RegExp(`index\\.html#${number}\\)`,'g')) ?? []).length,1);
});
test('类型不正确的嵌套内容返回字段错误而不崩溃',async()=>{
 const {loadCourse}=await api();
 for(const change of [meta=>{meta.steps=[null];},meta=>{meta.ruleTable={caption:'table',headers:['a'],rows:'bad'};},meta=>{meta.prerequisites={bad:true};},meta=>{meta.challenge={objective:'task',requirements:[],hints:[],starterFile:'main.cpp',cases:[null]};},meta=>{meta.relatedExample=123;},meta=>{meta.challenge={objective:'task',requirements:[],hints:[],starterFile:123,cases:[]};}]){
  const dir=fixture();try{const file=path.join(dir,'content/one/ch01-01/lesson.json'),meta=JSON.parse(fs.readFileSync(file,'utf8'));change(meta);fs.writeFileSync(file,JSON.stringify(meta));let result;assert.doesNotThrow(()=>{result=loadCourse(dir);});assert.ok(result.errors.length);}finally{fs.rmSync(dir,{recursive:true,force:true});}
 }
 const dir=fixture();try{const file=path.join(dir,'content/course.json'),meta=JSON.parse(fs.readFileSync(file,'utf8'));meta.learningPaths=[null];fs.writeFileSync(file,JSON.stringify(meta));let result;assert.doesNotThrow(()=>{result=loadCourse(dir);});assert.ok(result.errors.length);}finally{fs.rmSync(dir,{recursive:true,force:true});}
});
test('合法main空白可以进入格式化流程',async()=>{
 const {loadCourse}=await api(),dir=fixture();
 try{const file=path.join(dir,'content/one/ch01-01/main.cpp');fs.writeFileSync(file,fs.readFileSync(file,'utf8').replace('int main()', 'int  \nmain()'));assert.deepEqual(loadCourse(dir).errors,[]);}finally{fs.rmSync(dir,{recursive:true,force:true});}
});

function editMeta(dir, change) {
 const file=path.join(dir,'content/one/ch01-01/lesson.json');
 const meta=JSON.parse(fs.readFileSync(file,'utf8'));change(meta);fs.writeFileSync(file,JSON.stringify(meta));
}

test('审查13：嵌套授课文字和每个选项不能是空白',async()=>{
 const {loadCourse}=await api();
 const changes=[
  m=>{m.steps[0].title='';},m=>{m.steps[0].body=' \n ';},m=>{m.steps[0].focus=[' '];},
  m=>{m.quiz.question='';},m=>{m.quiz.options[1]=' ';},m=>{m.quiz.explanation='';},m=>{m.refs[0].label='';},
  m=>{m.pitfalls=[{mistake:' ',reason:'because',prevention:'check'}];},m=>{m.followup={question:'why',answer:' '};},
  m=>{m.challenge={objective:' ',requirements:['do'],hints:['hint'],starterFile:'main.cpp',cases:[{label:' ',input:'stdin.txt',output:'expected.txt'}]};}
 ];
 for(const change of changes){const dir=fixture();try{editMeta(dir,change);assert.ok(loadCourse(dir).errors.length,'空白授课内容被接受');}finally{fs.rmSync(dir,{recursive:true,force:true});}}
});

test('审查15：损坏schema必须返回文件诊断，不能降级或崩溃',async()=>{
 const {loadCourse}=await api();
 for(const name of ['course.schema.json','chapter.schema.json','lesson.schema.json'])for(const text of ['', '{}','null','{"type":"unknown"}','{"type":"object","properties":{"id":null},"required":["id"],"additionalProperties":false}']){
  const dir=fixture();try{fs.writeFileSync(path.join(dir,'content',name),text);let result;assert.doesNotThrow(()=>{result=loadCourse(dir);});assert.ok(result.errors.some(e=>e.includes(name)),name+' 被静默接受');}finally{fs.rmSync(dir,{recursive:true,force:true});}
 }
});

test('审查16：注释和字面量中的main不能冒充程序入口',async()=>{
 const {loadCourse}=await api();
 for(const source of ['// int main()\nint value = 42;\n','const char* text = "int main() { }";\nint value = 42;\n','const char* text = R"tag(int main() { })tag";\nint value = 42;\n','int main();\nint value = 42;\n']){
  const dir=fixture();try{fs.writeFileSync(path.join(dir,'content/one/ch01-01/main.cpp'),source);editMeta(dir,m=>{for(const step of m.steps)step.focus=['int value'];});assert.ok(loadCourse(dir).errors.some(e=>e.includes('完整示例需要 main')),source);}finally{fs.rmSync(dir,{recursive:true,force:true});}
 }
});

test('审查17：错误元数据ID和不存在依赖同时给出诊断',async()=>{
 const {loadCourse}=await api(),dir=fixture();
 try{editMeta(dir,m=>{m.id='mismatch';m.prerequisites=['missing'];});let result;assert.doesNotThrow(()=>{result=loadCourse(dir);});assert.ok(result.errors.some(e=>e.includes('.id:')));assert.ok(result.errors.some(e=>e.includes('lesson.json.prerequisites')&&e.includes('missing')));}finally{fs.rmSync(dir,{recursive:true,force:true});}
});

test('审查18：历史草稿归档必须为ID到源码数组的映射',async()=>{
 const {loadBaselines,renderCourse,loadCourse}=await api(),dir=fixture();
 try{
  for(const value of [null,[],{'ch01-01':'code'},{'ch01-01':[1]},{'../bad':['code']}]){fs.writeFileSync(path.join(dir,'content/legacy-drafts.json'),JSON.stringify(value));assert.throws(()=>loadBaselines(dir),/legacy-drafts\.json/);}
  const legacy={'removed-lesson':['int main() {}\n','int main(){return 0;}\n']};fs.writeFileSync(path.join(dir,'content/legacy-drafts.json'),JSON.stringify(legacy));const loaded=loadBaselines(dir);assert.deepEqual(loaded,legacy);const context={};vm.runInNewContext(renderCourse(loadCourse(dir).course,loaded).baselines,context);assert.equal(JSON.stringify(context.CppDraftBaselines),JSON.stringify(legacy));
 }finally{fs.rmSync(dir,{recursive:true,force:true});}
});

function assetFixture(dir){
 fs.mkdirSync(path.join(dir,'scripts'),{recursive:true});fs.copyFileSync(path.join(base,'scripts/cpp-source.mjs'),path.join(dir,'scripts/cpp-source.mjs'));
 for(const name of ['index.html','learning.js','app.js','draft-state.js','source-focus.js','study-state.js','challenges.js','runner.js','syntax-check.js','editor.js','style.css','format-worker.js','.clang-format'])fs.copyFileSync(path.join(base,name),path.join(dir,name));
 for(const [name,text] of Object.entries({'vendor/monaco/loader.js':'// loader','vendor/monaco/editor/editor.main.js':'// editor','vendor/clang-format/clang-format-web.js':'// wrapper','vendor/clang-format/clang-format.js':'// runtime','vendor/clang-format/clang-format-binding.js':'// binding','vendor/clang-format/clang-format.wasm':'wasm'})){const file=path.join(dir,name);fs.mkdirSync(path.dirname(file),{recursive:true});fs.writeFileSync(file,text);}
}

test('审查19：仅修改页面一级脚本或动态依赖也改变资源版本',async()=>{
 const {loadCourse,renderCourse,writeGenerated,compareGenerated}=await api(),dir=fixture();
 try{assetFixture(dir);const result=renderCourse(loadCourse(dir).course,{});writeGenerated(dir,result);assert.deepEqual(compareGenerated(dir,result),[]);
  for(const name of ['source-focus.js','runner.js','syntax-check.js','study-state.js','editor.js','app.js','style.css','vendor/monaco/editor/editor.main.js','vendor/clang-format/clang-format-binding.js','vendor/clang-format/clang-format.wasm','.clang-format','format-worker.js']){
   const file=path.join(dir,name),before=fs.readFileSync(file);fs.appendFileSync(file,'\nchanged');assert.ok(compareGenerated(dir,result).includes('index.html'),name+' 版本未改变');fs.writeFileSync(file,before);
  }
 }finally{fs.rmSync(dir,{recursive:true,force:true});}
});

test('审查20：题目未修改也禁止版本回退，修改后同版本也拒绝',async()=>{
 const {loadCourse,renderCourse,validateQuizRevisions}=await api(),dir=fixture();
 try{editMeta(dir,m=>{m.quizRevision=8;});const prior=loadCourse(dir).course;fs.writeFileSync(path.join(dir,'curriculum.js'),renderCourse(prior,{}).curriculum);editMeta(dir,m=>{m.quizRevision=3;});assert.ok(validateQuizRevisions(dir,loadCourse(dir).course).some(e=>e.includes('quizRevision')));editMeta(dir,m=>{m.quizRevision=8;m.quiz.question+='改题';});assert.ok(validateQuizRevisions(dir,loadCourse(dir).course).some(e=>e.includes('quizRevision')));}finally{fs.rmSync(dir,{recursive:true,force:true});}
});

test('审查20：独立题目版本基线能重建损坏生成物而保留历史版本',async()=>{
 const {loadCourse,renderCourse,validateQuizRevisions,writeGenerated,compareGenerated}=await api(),dir=fixture();
 try{assetFixture(dir);editMeta(dir,m=>{m.quizRevision=8;});const result=renderCourse(loadCourse(dir).course,{});writeGenerated(dir,result);
  for(const text of ['globalThis.CppCourse = {};','globalThis.CppCourse = null;','broken {']){
   fs.writeFileSync(path.join(dir,'curriculum.js'),text);assert.deepEqual(validateQuizRevisions(dir,loadCourse(dir).course),[]);writeGenerated(dir,result);assert.deepEqual(compareGenerated(dir,result),[]);
  }
  fs.writeFileSync(path.join(dir,'curriculum.js'),'globalThis.CppCourse = {};');editMeta(dir,m=>{m.quizRevision=3;});assert.ok(validateQuizRevisions(dir,loadCourse(dir).course).some(e=>e.includes('quizRevision')));
 }finally{fs.rmSync(dir,{recursive:true,force:true});}
});

test('审查19：生成的薄包装用同版本加载官方依赖和WASM',async()=>{
 const {loadCourse,renderCourse,writeGenerated}=await api(),dir=fixture();
 try{assetFixture(dir);
  for(const name of ['clang-format-web.js','clang-format.js','clang-format-binding.js','LICENSE'])fs.copyFileSync(path.join(base,'vendor/clang-format',name),path.join(dir,'vendor/clang-format',name));
  fs.rmSync(path.join(dir,'vendor/clang-format/clang-format.wasm'));fs.symlinkSync(path.join(base,'vendor/clang-format/clang-format.wasm'),path.join(dir,'vendor/clang-format/clang-format.wasm'));
  writeGenerated(dir,renderCourse(loadCourse(dir).course,{}));const html=fs.readFileSync(path.join(dir,'index.html'),'utf8');const context={};vm.runInNewContext(html.match(/<script id="cpp-asset-versions">([\s\S]*?)<\/script>/)[1],context);
  assert.match(context.CppAssetVersions.monaco,/^[a-f0-9]{12}$/);assert.match(context.CppAssetVersions.formatter,/^[a-f0-9]{12}$/);
  const wrapper=fs.readFileSync(path.join(dir,'generated/clang-format-web.js'),'utf8');const dependencies=[...wrapper.matchAll(/(?:from|import)\s*["']([^"']+\.js\?v=([a-f0-9]+))["']/g)];assert.equal(dependencies.length,3);assert.ok(dependencies.every(item=>item[2]===context.CppAssetVersions.formatter));
  const {pathToFileURL}=require('node:url');const generated=await import(pathToFileURL(path.join(dir,'generated/clang-format-web.js')).href+'?v='+context.CppAssetVersions.formatter);await generated.default(fs.readFileSync(path.join(base,'vendor/clang-format/clang-format.wasm')));assert.ok(generated.format('int main(){return 0;}','main.cpp',fs.readFileSync(path.join(base,'.clang-format'),'utf8')).includes('\n    return 0;'));
 }finally{fs.rmSync(dir,{recursive:true,force:true});}
});
test('最低标准输出扩展保持非空字符串约束',async()=>{
 const {loadCourse}=await api(),dir=fixture();
 try{editMeta(dir,m=>{m.minimumExpectedOutputs=['normal\n'];m.minimumFallbackOutputs=['unsupported\n'];});assert.deepEqual(loadCourse(dir).errors,[]);editMeta(dir,m=>{m.minimumFallbackOutputs=[' '];});assert.ok(loadCourse(dir).errors.some(e=>e.includes('minimumFallbackOutputs')));}finally{fs.rmSync(dir,{recursive:true,force:true});}
});
test('审查20：移除课时的版本历史保留，旧ID复用不能降级',async()=>{
 const {loadCourse,renderCourse,writeGenerated,validateQuizRevisions}=await api(),dir=fixture();
 try{assetFixture(dir);editMeta(dir,m=>{m.quizRevision=8;});const course=loadCourse(dir).course;writeGenerated(dir,renderCourse(course,{}));
  const replacement=JSON.parse(JSON.stringify(course));replacement.chapters[0].lessons[0].id='replacement';writeGenerated(dir,renderCourse(replacement,{}));
  const history=JSON.parse(fs.readFileSync(path.join(dir,'content/quiz-history.json'),'utf8'));assert.equal(history['ch01-01'].revision,8);
  fs.writeFileSync(path.join(dir,'curriculum.js'),'globalThis.CppCourse = {};');course.chapters[0].lessons[0].quizRevision=3;assert.ok(validateQuizRevisions(dir,course).some(e=>e.includes('版本不能回退')));
 }finally{fs.rmSync(dir,{recursive:true,force:true});}
});

test('审查16：续行注释和类成员不能冒充全局main',async()=>{
 const {loadCourse}=await api();
 for(const source of ['// continued '+String.fromCharCode(92)+'\nint main() {}\nint value = 42;\n','struct Fake { int main() {} };\nint value = 42;\n']){const dir=fixture();try{fs.writeFileSync(path.join(dir,'content/one/ch01-01/main.cpp'),source);editMeta(dir,m=>{for(const step of m.steps)step.focus=['int value'];});assert.ok(loadCourse(dir).errors.some(e=>e.includes('完整示例需要 main')));}finally{fs.rmSync(dir,{recursive:true,force:true});}}
});
test('审查20：源题目缺失时保留字段诊断而不因旧版本比较崩溃',async()=>{
 const {loadCourse,renderCourse,validateQuizRevisions}=await api(),dir=fixture();
 try{fs.writeFileSync(path.join(dir,'curriculum.js'),renderCourse(loadCourse(dir).course,{}).curriculum);editMeta(dir,m=>{delete m.quiz;});const result=loadCourse(dir);assert.ok(result.errors.some(e=>e.includes('quiz')));assert.doesNotThrow(()=>validateQuizRevisions(dir,result.course));}finally{fs.rmSync(dir,{recursive:true,force:true});}
});
