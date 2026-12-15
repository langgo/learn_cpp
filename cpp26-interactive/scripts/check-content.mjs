import path from 'node:path';
import {fileURLToPath} from 'node:url';
import {loadCourse,loadBaselines,renderCourse,compareGenerated,validateQuizRevisions} from './content.mjs';
import {formatSources} from './format-examples.mjs';
const root=path.resolve(path.dirname(fileURLToPath(import.meta.url)),'..');
const {course,errors}=loadCourse(root);errors.push(...validateQuizRevisions(root,course));
if(!errors.length){const formatting=await formatSources(root);errors.push(...formatting.errors,...formatting.changed.map(file=>`${file}: 未格式化`));}
if(!errors.length)errors.push(...compareGenerated(root,renderCourse(course,loadBaselines(root))).map(name=>`${name}: 生成物过期，请运行 node scripts/build-course.mjs`));
if(errors.length){console.error(errors.join('\n'));process.exitCode=1;}else console.log('内容结构、定位、路线、题目版本与生成物全部一致');
