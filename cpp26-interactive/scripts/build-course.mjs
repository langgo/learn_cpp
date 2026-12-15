import fs from 'node:fs';
import path from 'node:path';
import {fileURLToPath} from 'node:url';
import {loadCourse,loadBaselines,renderCourse,writeGenerated,compareGenerated,validateQuizRevisions} from './content.mjs';
import {formatSources} from './format-examples.mjs';
const root=path.resolve(path.dirname(fileURLToPath(import.meta.url)),'..');
const {course,errors}=loadCourse(root);errors.push(...validateQuizRevisions(root,course));
if(!errors.length){const formatting=await formatSources(root);errors.push(...formatting.errors,...formatting.changed.map(file=>`${file}: 未格式化，运行 node scripts/format-examples.mjs --write`));}
if(errors.length){console.error(errors.join('\n'));process.exitCode=1;}else{
 const result=renderCourse(course,loadBaselines(root));
 if(process.argv.includes('--check')){const stale=compareGenerated(root,result);if(stale.length){console.error('生成物过期：'+stale.join('、')+'。运行 node scripts/build-course.mjs');process.exitCode=1;}else console.log('内容与生成物一致');}
 else{writeGenerated(root,result);console.log(`已生成 ${course.chapters.length} 章、${course.chapters.flatMap(c=>c.lessons).length} 个知识点`);}
}
