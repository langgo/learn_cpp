import fs from 'node:fs';
import path from 'node:path';
import {pathToFileURL,fileURLToPath} from 'node:url';
import {loadCourse} from './content.mjs';
import {formatCpp} from './cpp-source.mjs';

export async function formatSources(root,{write=false,lessonId=null}={}){
  const {course,errors,locations}=loadCourse(root);
  if(errors.length)return {errors,checked:0,changed:[]};
  const lessons=course.chapters.flatMap(c=>c.lessons).filter(l=>!lessonId||l.id===lessonId);
  if(!lessons.length)return {errors:[`知识点不存在：${lessonId}`],checked:0,changed:[]};
  const api=await import(pathToFileURL(path.join(root,'vendor/clang-format/clang-format-web.js')).href);
  await api.default(fs.readFileSync(path.join(root,'vendor/clang-format/clang-format.wasm')));
  const style=fs.readFileSync(path.join(root,'.clang-format'),'utf8'), changed=[];
  function sources(folder){return fs.readdirSync(folder,{withFileTypes:true}).sort((a,b)=>a.name.localeCompare(b.name,'en')).flatMap(item=>item.name==='.agents'?[]:item.isDirectory()?sources(path.join(folder,item.name)):/\.(cpp|hpp|cppm)$/.test(item.name)?[path.join(folder,item.name)]:[]);}
  let checked=0;
  const files=lessons.flatMap(lesson=>sources(locations.get(lesson.id).folder));
  if(!lessonId && fs.existsSync(path.join(root,'examples')))files.push(...sources(path.join(root,'examples')));
  const formatErrors=[], pending=[];
  for(const file of new Set(files)){
    const code=fs.readFileSync(file,'utf8');checked++;
    try {
      const formatted=formatCpp(api,code,path.basename(file),style);
      if(formatted!==code){changed.push(path.relative(root,file));pending.push([file,formatted]);}
    } catch(error) { formatErrors.push(`${path.relative(root,file)}: ${error.message}`); }
  }
  // 任何一个文件未通过词法守门时，都不写入这个批次的文件。
  if(write && !formatErrors.length)for(const [file,formatted] of pending)fs.writeFileSync(file,formatted);
  return {errors:formatErrors,checked,changed};
}

if(process.argv[1]&&path.resolve(process.argv[1])===fileURLToPath(import.meta.url)){
  const root=path.resolve(path.dirname(fileURLToPath(import.meta.url)),'..'),index=process.argv.indexOf('--lesson');
  const result=await formatSources(root,{write:process.argv.includes('--write'),lessonId:index>=0?process.argv[index+1]:null});
  if(result.errors.length){console.error(result.errors.join('\n'));process.exitCode=1;}
  else if(result.changed.length&&!process.argv.includes('--write')){console.error('尚未格式化：\n'+result.changed.join('\n')+'\n运行 node scripts/format-examples.mjs --write');process.exitCode=1;}
  else console.log(`检查 ${result.checked} 个源码文件，${process.argv.includes('--write')?'格式化':'差异'} ${result.changed.length} 个`);
}
