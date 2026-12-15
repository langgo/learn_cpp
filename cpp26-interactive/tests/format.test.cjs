const { test } = require('node:test');
const assert = require('node:assert/strict');
const fs = require('node:fs');
const path = require('node:path');
const vm = require('node:vm');
const { pathToFileURL } = require('node:url');
const base = path.join(__dirname, '..');
let ready;
async function formatter() {
  if (!ready) ready = (async () => {
    const api = await import(pathToFileURL(path.join(base, 'vendor/clang-format/clang-format-web.js')).href);
    await api.default(fs.readFileSync(path.join(base, 'vendor/clang-format/clang-format.wasm')));
    return api;
  })();
  return ready;
}
const style = fs.readFileSync(path.join(base, '.clang-format'), 'utf8');
test('真实 clang-format 对 C++ 代码缩进并保留字符串内容', async () => {
  const api = await formatter();
  const source = 'int main(){int value=3; const char* text="a b"; if(value){value+=2;}}';
  const result = api.format(source, 'main.cpp', style);
  assert.match(result, /\n    int value = 3;/);
  assert.ok(result.includes('"a b"'));
  assert.equal(api.format(result, 'main.cpp', style), result);
});
test('全部当前知识点都能格式化，C++ token 和字符串化内容保持一致', async () => {
  const api = await formatter();
  const { formatCpp, cppMeaning } = await import('../scripts/cpp-source.mjs');
  const context = {};
  vm.runInNewContext(fs.readFileSync(path.join(base, 'curriculum.js'), 'utf8'), context);
  for (const lesson of context.CppCourse.chapters.flatMap(chapter => chapter.lessons)) {
    const result = formatCpp(api, lesson.code, 'main.cpp', style);
    assert.ok(result.trim(), lesson.id);
    assert.deepEqual(cppMeaning(result), cppMeaning(lesson.code), lesson.id + ' 格式化改变了 C++ token 或字符串化内容');
    assert.equal(result, lesson.code, lesson.id + ' 尚未按课程规则格式化');
  }
});

function formatFixture(){
 const parent=path.join(base,'.agents/review-repair/build');fs.mkdirSync(parent,{recursive:true});const dir=fs.mkdtempSync(path.join(parent,'format-test-'));
 fs.mkdirSync(path.join(dir,'content/one/ch01-01'),{recursive:true});
 for(const name of ['source-focus.js','.clang-format'])fs.copyFileSync(path.join(base,name),path.join(dir,name));
 for(const name of ['course.schema.json','chapter.schema.json','lesson.schema.json'])fs.copyFileSync(path.join(base,'content',name),path.join(dir,'content',name));
 for(const name of ['lesson.json','main.cpp','stdin.txt','expected.txt'])fs.copyFileSync(path.join(base,'content/01-running-compilation/ch01-01',name),path.join(dir,'content/one/ch01-01',name));
 fs.writeFileSync(path.join(dir,'content/course.json'),JSON.stringify({title:'test',sections:[{id:'basics',title:'基础'}],chapters:['one'],learningPaths:[]}));
 fs.writeFileSync(path.join(dir,'content/one/chapter.json'),JSON.stringify({id:'ch01',title:'one',summary:'one',section:'basics',lessons:['ch01-01']}));
 fs.symlinkSync(path.join(base,'vendor'),path.join(dir,'vendor'),'dir');return dir;
}
test('审查21：全范围格式检查覆盖examples，指定课时写入不修改配套目录',async()=>{
 const {formatSources}=await import('../scripts/format-examples.mjs'),dir=formatFixture();
 try{const file=path.join(dir,'examples/demo/main.cpp');fs.mkdirSync(path.dirname(file),{recursive:true});const source='int main(){return 0;}\n';fs.writeFileSync(file,source);
  const result=await formatSources(dir);assert.deepEqual(result.errors,[]);assert.ok(result.changed.includes('examples/demo/main.cpp'));assert.equal(result.checked,2);
  await formatSources(dir,{write:true,lessonId:'ch01-01'});assert.equal(fs.readFileSync(file,'utf8'),source);
  await formatSources(dir,{write:true});assert.notEqual(fs.readFileSync(file,'utf8'),source);assert.deepEqual((await formatSources(dir)).changed,[]);
 }finally{fs.rmSync(dir,{recursive:true,force:true});}
});
test('审查32：自动保护未知名字的字符串化宏，真实编译输出不变',async()=>{
 const api=await formatter();const {formatCpp,cppMeaning}=await import('../scripts/cpp-source.mjs');
 const source='#include <iostream>\n#define TEXT(x) #x\nint main(){ std::cout << TEXT(a+b) << "\\n"; }\n';
 const formatted=formatCpp(api,source,'main.cpp',style);assert.ok(formatted.includes('TEXT(a+b)'));assert.deepEqual(cppMeaning(formatted),cppMeaning(source));
 assert.notDeepEqual(cppMeaning(source),cppMeaning(source.replace('TEXT(a+b)','TEXT(a + b)')));
 assert.notDeepEqual(cppMeaning('int value = a + +b;'),cppMeaning('int value = a++ + b;'));
 assert.notDeepEqual(cppMeaning('const char* s = "a b";'),cppMeaning('const char* s = "ab";'));
 const {spawnSync}=require('node:child_process');const dir=formatFixture();
 try{for(const [name,code] of [['before',source],['after',formatted]]){const file=path.join(dir,name+'.cpp'),exe=path.join(dir,name);fs.writeFileSync(file,code);const result=spawnSync(process.env.CXX||'clang++',['-std=c++98','-Wall','-Wextra','-pedantic',file,'-o',exe],{encoding:'utf8'});assert.equal(result.status,0,result.stderr);const run=spawnSync(exe,[],{encoding:'utf8'});assert.equal(run.status,0,run.stderr);assert.equal(run.stdout,'a+b\n');}}
 finally{fs.rmSync(dir,{recursive:true,force:true});}
});

test('审查32：包装宏、原始字符串和注释中的空白按各自规则保留',async()=>{
 const api=await formatter();const {formatCpp,cppMeaning}=await import('../scripts/cpp-source.mjs');
 const source='#define TEXT(x) #x\n#define WRAP(x) TEXT(x)\nint main(){const char* a=WRAP(a+b);const char* b=TEXT(a/**/+b);const char* r=R"raw(a b\n// int main() { })raw";}\n';
 const result=formatCpp(api,source,'main.cpp',style);assert.ok(result.includes('WRAP(a+b)'));assert.deepEqual(cppMeaning(source),cppMeaning(result));
 assert.notDeepEqual(cppMeaning('#define TEXT(x) #x\nTEXT(a/**/+b)'),cppMeaning('#define TEXT(x) #x\nTEXT(a+b)'));
 assert.deepEqual(cppMeaning('int a=1; // a comment\n'),cppMeaning('int a = 1; /* another comment */\n'));
});

test('审查32：守门拒绝token变化和字符串化空白变化',async()=>{
 const {formatCpp,cppMeaning}=await import('../scripts/cpp-source.mjs');
 const source='#define TEXT(x) #x\nint main(){const char* s=TEXT(a+b);}\n';
 // 模拟格式化依赖给出错误结果，断言自己的拒写行为，而非模拟对象。
 for(const result of [source.replace('a+b','a + b'),source.replace('const char*','char*')])assert.throws(()=>formatCpp({format:()=>result},source,'main.cpp',style),/格式化改变了 C\+\+ token/);
 assert.notDeepEqual(cppMeaning('#define F(x) (x)\n'),cppMeaning('#define F (x) (x)\n'));
});
test('审查32：按预处理token识别带注释、替代符号和中文名字的宏',async()=>{
 const {whitespaceSensitiveMacros}=await import('../scripts/cpp-source.mjs');
 const source='#/**/define 文本(x) %:x\n#define 包装(x) 文本(x)\nconst char* raw=R"raw(\n#define PHANTOM(x) #x\n)raw";\n';
 assert.deepEqual(whitespaceSensitiveMacros(source),['包装','文本']);
});
