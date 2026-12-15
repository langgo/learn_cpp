const {test}=require('node:test');
const assert=require('node:assert/strict');
const fs=require('node:fs');
const path=require('node:path');
const {spawnSync}=require('node:child_process');
const base=path.resolve(__dirname,'..');
const candidates=[process.env.CXX,'/opt/homebrew/opt/llvm@20/bin/clang++','clang++'].filter(Boolean);
const compiler=candidates.find(file=>spawnSync(file,['--version'],{encoding:'utf8'}).status===0);
function workspace(t){
 const parent=path.join(base,'.agents/review-repair/build');fs.mkdirSync(parent,{recursive:true});
 const dir=fs.mkdtempSync(path.join(parent,'compile-test-'));t.after(()=>fs.rmSync(dir,{recursive:true,force:true}));return dir;
}
function compile(args){
 const result=spawnSync(compiler,args,{cwd:base,encoding:'utf8',timeout:60000});
 assert.equal(result.status,0,result.stderr||String(result.error));assert.equal(result.stderr,'');
}
function run(file,expected){
 const result=spawnSync(file,[],{cwd:path.dirname(file),encoding:'utf8',timeout:10000});
 assert.equal(result.status,0,result.stderr||String(result.error));assert.equal(result.stdout,expected);
}
test('审查16：每个综合练习starter按声明最低标准可编译', {skip:!compiler},async t=>{
 const {loadCourse}=await import('../scripts/content.mjs');const {course,locations}=loadCourse(base);
 const dir=workspace(t),starters=course.chapters.flatMap(chapter=>chapter.lessons).filter(lesson=>lesson.challenge);
 assert.ok(starters.length>0);
 for(const lesson of starters){const standard=lesson.standard===26?'c++2c':'c++'+lesson.standard;
  compile(['-std='+standard,'-Wall','-Wextra','-pedantic',locations.get(lesson.id).starter,'-o',path.join(dir,lesson.id)]);
 }
});
for(const [name,standard,files,expected] of [
 ['translation-units',98,['main.cpp','calc.cpp'],'42\n'],
 ['include-guard',11,['main.cpp'],'6\n'],
 ['linkage',17,['main.cpp','other.cpp'],'external shared: true\ninline shared: true\ninternal shared: false\n'],
])test('审查16：正式配套例子 '+name+' 编译链接并核对输出',{skip:!compiler},t=>{
 const dir=workspace(t),exe=path.join(dir,'example');compile(['-std=c++'+standard,'-Wall','-Wextra','-pedantic',...files.map(file=>path.join(base,'examples',name,file)),'-o',exe]);run(exe,expected);
});
test('审查16：正式命名模块构建BMI并链接导入入口',{skip:!compiler||!spawnSync(compiler,['--version'],{encoding:'utf8'}).stdout.includes('clang')},t=>{
 const dir=workspace(t),pcm=path.join(dir,'course_math.pcm'),obj=path.join(dir,'course_math.o'),exe=path.join(dir,'named-main');
 compile(['-std=c++20','-Wall','-Wextra','-pedantic','--precompile',path.join(base,'examples/modules/course_math.cppm'),'-o',pcm]);
 compile(['-std=c++20','-c',pcm,'-o',obj]);
 compile(['-std=c++20','-Wall','-Wextra','-pedantic','-fmodule-file=course_math='+pcm,path.join(base,'examples/modules/named-main.cpp'),obj,'-o',exe]);run(exe,'6\n');
});
