import fs from 'node:fs';
import path from 'node:path';
import vm from 'node:vm';
import crypto from 'node:crypto';
import {hasMainDefinition} from './cpp-source.mjs';

const learningContext = {};
vm.runInNewContext(fs.readFileSync(new URL('../learning.js', import.meta.url), 'utf8'), learningContext);
const { lessonAddress } = learningContext.CppLearning;

export const digest = text => crypto.createHash('sha256').update(text).digest('hex');
const plain = value => value && typeof value === 'object' && !Array.isArray(value);
const jsonText = value => JSON.stringify(value, null, 2) + '\n';

function schemaProblems(schema, requiredFields) {
  const errors = [], keywords = new Set(['$schema','title','description','type','additionalProperties','required','properties','$defs','$ref','enum','minLength','pattern','format','minimum','minItems','items']);
  function inspect(node, where, references = new Set()) {
    if (!plain(node) || !Object.keys(node).length) { errors.push(`${where}: schema 必须是非空对象`); return; }
    for (const key of Object.keys(node)) if (!keywords.has(key)) errors.push(`${where}.${key}: 不支持的 schema 规则`);
    if (!node.type && !node.$ref && !node.enum) errors.push(`${where}: 缺少类型、枚举或引用约束`);
    if (node.type && !['object','array','string','integer','boolean'].includes(node.type)) errors.push(`${where}.type: 无效类型`);
    if (node.enum !== undefined && (!Array.isArray(node.enum) || !node.enum.length)) errors.push(`${where}.enum: 应为非空数组`);
    for (const key of ['minLength','minItems']) if (node[key] !== undefined && (!Number.isInteger(node[key]) || node[key] < 0)) errors.push(`${where}.${key}: 应为非负整数`);
    if (node.minimum !== undefined && (typeof node.minimum !== 'number' || !Number.isFinite(node.minimum))) errors.push(`${where}.minimum: 应为有限数`);
    if (node.pattern !== undefined) { try { if (typeof node.pattern !== 'string') throw Error(); new RegExp(node.pattern); } catch { errors.push(`${where}.pattern: 无效正则表达式`); } }
    if (node.format !== undefined && node.format !== 'uri') errors.push(`${where}.format: 不支持的格式`);
    if (node.required !== undefined && (!Array.isArray(node.required) || !node.required.every(key => typeof key === 'string' && plain(node.properties) && key in node.properties))) errors.push(`${where}.required: 必填字段应在 properties 中声明`);
    if (node.additionalProperties !== undefined && typeof node.additionalProperties !== 'boolean') errors.push(`${where}.additionalProperties: 应为布尔值`);
    if (node.type === 'object' && !plain(node.properties)) errors.push(`${where}.properties: 应为对象`);
    if (node.type === 'array' && !plain(node.items)) errors.push(`${where}.items: 缺少元素规则`);
    if (node.$ref !== undefined) {
      if (typeof node.$ref !== 'string' || !node.$ref.startsWith('#/$defs/')) errors.push(`${where}.$ref: 仅支持本文件定义引用`);
      else {
        const name = node.$ref.slice('#/$defs/'.length);
        if (!plain(schema.$defs?.[name])) errors.push(`${where}.$ref: 定义不存在 ${name}`);
        else if (references.has(name)) errors.push(`${where}.$ref: 循环引用 ${name}`);
        else inspect(schema.$defs[name], `${where}.$ref`, new Set([...references, name]));
      }
    }
    for (const [key, child] of Object.entries(plain(node.properties) ? node.properties : {})) inspect(child, `${where}.properties.${key}`, references);
    if (plain(node.items)) inspect(node.items, `${where}.items`, references);
    if (node.$defs !== undefined && !plain(node.$defs)) errors.push(`${where}.$defs: 应为对象`);
    for (const [key, child] of Object.entries(plain(node.$defs) ? node.$defs : {})) inspect(child, `${where}.$defs.${key}`, new Set([key]));
  }
  inspect(schema, 'schema');
  if (!plain(schema) || schema.type !== 'object' || schema.additionalProperties !== false || !Array.isArray(schema.required) || !requiredFields.every(key => schema.required.includes(key) && plain(schema.properties?.[key]))) errors.push('schema: 未识别的内容 schema，缺少必需字段约束');
  return errors;
}

export function validateSchema(value, schema, where, errors, rootSchema = schema) {
  if (schema.$ref) {
    const name = schema.$ref.replace('#/$defs/', '');
    const definition = rootSchema.$defs?.[name];
    if (!definition) errors.push(`${where}: 无效 schema 引用 ${schema.$ref}`);
    else validateSchema(value, definition, where, errors, rootSchema);
    return;
  }
  const types = { object:plain, array:Array.isArray, string:v=>typeof v==='string', integer:Number.isInteger, boolean:v=>typeof v==='boolean' };
  if (schema.type && !types[schema.type]?.(value)) { errors.push(`${where}: 应为 ${schema.type}`); return; }
  if (schema.enum && !schema.enum.includes(value)) errors.push(`${where}: 必须是 ${schema.enum.join(' / ')}`);
  if (typeof value === 'string') {
    if (schema.minLength && value.trim().length < schema.minLength) errors.push(`${where}: 不能为空`);
    if (schema.pattern && !new RegExp(schema.pattern).test(value)) errors.push(`${where}: 格式不合法`);
    if (schema.format === 'uri') { try { if (new URL(value).protocol !== 'https:') throw Error(); } catch { errors.push(`${where}: 必须是 https URL`); } }
  }
  if (typeof value === 'number' && schema.minimum !== undefined && value < schema.minimum) errors.push(`${where}: 小于 ${schema.minimum}`);
  if (Array.isArray(value)) {
    if (schema.minItems && value.length < schema.minItems) errors.push(`${where}: 至少 ${schema.minItems} 项`);
    if (schema.items) value.forEach((item,index)=>validateSchema(item,schema.items,`${where}[${index}]`,errors,rootSchema));
  }
  if (plain(value)) {
    for (const key of schema.required ?? []) if (!(key in value)) errors.push(`${where}.${key}: 缺少必填字段`);
    for (const [key,item] of Object.entries(value)) {
      if (schema.properties?.[key]) validateSchema(item,schema.properties[key],`${where}.${key}`,errors,rootSchema);
      else if (schema.additionalProperties === false) errors.push(`${where}.${key}: 未知字段，请检查拼写`);
    }
  }
}

export function loadCourse(root) {
  root=path.resolve(root);
  const errors=[], locations=new Map(), inputs=new Map();
  const label=file=>path.relative(root,file);
  const read=(file,required=true)=>{
    try { const text=fs.readFileSync(file,'utf8');inputs.set(label(file),text);return text; }
    catch(error){if(required)errors.push(`${label(file)}: ${error.code==='ENOENT'?'缺少文件':error.message}`);return '';}
  };
  const parse=(file,required=true)=>{const text=read(file,required);if(!text)return {};try{return JSON.parse(text);}catch(error){errors.push(`${label(file)}: JSON 格式错误，${error.message}`);return {};}};
  const manifest=parse(path.join(root,'content/course.json'));
  if(!plain(manifest))return {course:{chapters:[]},errors:['content/course.json: 应为对象'],locations,inputs};
  const manifestSchema=parse(path.join(root,'content/course.schema.json'));
  const chapterSchema=parse(path.join(root,'content/chapter.schema.json'));
  const schema=parse(path.join(root,'content/lesson.schema.json'));
  for (const [name, value, required] of [
    ['course.schema.json',manifestSchema,['title','sections','chapters','learningPaths']],
    ['chapter.schema.json',chapterSchema,['id','title','summary','section','lessons']],
    ['lesson.schema.json',schema,['id','title','intro','standard','steps','trap','experiment','quiz','refs']],
  ]) errors.push(...schemaProblems(value, required).map(error => `content/${name}: ${error}`));
  if (errors.length) return {course:{chapters:[]},errors,locations,inputs};
  validateSchema(manifest,manifestSchema,'content/course.json',errors);
  const lessonSchema=schema;
  const sourceContext={};
  try { vm.runInNewContext(read(path.join(root,'source-focus.js')),sourceContext); } catch(error){errors.push(`source-focus.js: ${error.message}`);}
  const sections=Array.isArray(manifest.sections)?manifest.sections:[];
  const sectionIds=new Set();
  sections.forEach((section,index)=>{
    if(!plain(section)||!section.id||!section.title)errors.push(`content/course.json.sections[${index}]: 需要 id 和 title`);
    if(sectionIds.has(section?.id))errors.push(`content/course.json.sections[${index}].id: 重复`);
    sectionIds.add(section?.id);
  });
  const course={title:manifest.title,sections,chapters:[],learningPaths:Array.isArray(manifest.learningPaths)?manifest.learningPaths:[]};
  const chapterIds=new Set(),lessonIds=new Set();
  if(!Array.isArray(manifest.chapters)||!manifest.chapters.length)errors.push('content/course.json.chapters: 至少一个章节');
  for(const directory of Array.isArray(manifest.chapters)?manifest.chapters:[]){
    if(typeof directory!=='string'||!/^[a-z0-9][a-z0-9-]*$/.test(directory)){errors.push(`content/course.json.chapters: 路径不合法 ${directory}`);continue;}
    const folder=path.join(root,'content',directory),file=path.join(folder,'chapter.json'),chapter=parse(file);
    if(!plain(chapter)){errors.push(`${label(file)}: 应为对象`);continue;}
    validateSchema(chapter,chapterSchema,label(file),errors);
    for(const key of ['id','title','summary','section'])if(typeof chapter[key]!=='string'||!chapter[key].trim())errors.push(`${label(file)}.${key}: 不能为空`);
    if(chapterIds.has(chapter.id))errors.push(`${label(file)}.id: 重复章节 ${chapter.id}`);chapterIds.add(chapter.id);
    if(!sectionIds.has(chapter.section))errors.push(`${label(file)}.section: 主题不存在 ${chapter.section}`);
    if(!Array.isArray(chapter.lessons)||!chapter.lessons.length){errors.push(`${label(file)}.lessons: 至少一个知识点`);continue;}
    const output={id:chapter.id,title:chapter.title,summary:chapter.summary,section:chapter.section,lessons:[]};
    for(const id of chapter.lessons){
      if(typeof id!=='string'||!/^[a-z][a-z0-9-]*$/.test(id)){errors.push(`${label(file)}.lessons: 知识点路径不合法 ${id}`);continue;}
      if(lessonIds.has(id))errors.push(`${label(file)}.lessons: 重复知识点 ${id}`);lessonIds.add(id);
      const leaf=path.join(folder,id),metaFile=path.join(leaf,'lesson.json'),rawMeta=parse(metaFile);validateSchema(rawMeta,lessonSchema,label(metaFile),errors);
      const meta=plain(rawMeta)?rawMeta:{};
      if(meta.id!==id)errors.push(`${label(metaFile)}.id: 必须与章节清单中的 ${id} 一致`);
      const {$schema,...lesson}=meta;
      lesson.code=read(path.join(leaf,'main.cpp'));lesson.expected=read(path.join(leaf,'expected.txt'));lesson.stdin=read(path.join(leaf,'stdin.txt'));
      lesson.flags ??='';lesson.outputNote ??='';
      if(!lesson.expected.trim())errors.push(`${directory}/${id}/expected.txt: 不能为空`);
      if(!hasMainDefinition(lesson.code))errors.push(`${directory}/${id}/main.cpp: 完整示例需要 main`);
      for(const [index,step] of (Array.isArray(lesson.steps)?lesson.steps:[]).entries()){
        if(!plain(step))continue;
        for(const [focusIndex,focus] of (Array.isArray(step.focus)?step.focus:[]).entries()){
          if(typeof focus!=='string'||!sourceContext.CppSource?.focusLines(lesson.code,[focus],{includeComments:step.focusInComments===true}).length)errors.push(`${label(metaFile)}.steps[${index}].focus[${focusIndex}]: 找不到实际代码定位`);
        }
      }
      const experimentFocus = lesson.experimentGuide?.focus;
      if (typeof experimentFocus === 'string' && sourceContext.CppSource?.focusLines(lesson.code, [experimentFocus]).length !== 1) {
        errors.push(`${label(metaFile)}.experimentGuide.focus: 必须匹配原例中的唯一代码行`);
      }
      if(lesson.quiz && (!Number.isInteger(lesson.quiz.correct)||lesson.quiz.correct<0||lesson.quiz.correct>=lesson.quiz.options?.length))errors.push(`${label(metaFile)}.quiz.correct: 超出选项范围`);
      if(plain(lesson.ruleTable)&&Array.isArray(lesson.ruleTable.rows)&&Array.isArray(lesson.ruleTable.headers)&&lesson.ruleTable.rows.some(row=>!Array.isArray(row)||row.length!==lesson.ruleTable.headers.length))errors.push(`${label(metaFile)}.ruleTable.rows: 列数与表头不一致`);
      if(typeof lesson.relatedExample==='string'){const target=path.resolve(root,lesson.relatedExample);if(!target.startsWith(root+path.sep)||!fs.existsSync(target))errors.push(`${label(metaFile)}.relatedExample: 配套文件不存在`);}
      if(plain(lesson.challenge)){
        const safeRead=relative=>{
          if(typeof relative!=='string')return '';
          const target=path.resolve(leaf,relative);
          if(!target.startsWith(leaf+path.sep)){errors.push(`${label(metaFile)}.challenge: 文件路径越界 ${relative}`);return '';}
          return read(target);
        };
        const challenge=lesson.challenge;
        lesson.challenge={objective:challenge.objective,requirements:challenge.requirements,hints:challenge.hints,starterCode:safeRead(challenge.starterFile),cases:(Array.isArray(challenge.cases)?challenge.cases:[]).filter(plain).map(item=>({label:item.label,stdin:safeRead(item.input),output:safeRead(item.output)}))};
        if(lesson.challenge.cases[0] && (lesson.challenge.cases[0].stdin!==lesson.stdin || lesson.challenge.cases[0].output.trimEnd()!==lesson.expected.trimEnd()))errors.push(`${label(metaFile)}.challenge.cases[0]: 必须对应默认 stdin.txt 和 expected.txt`);
      }
      locations.set(id,{directory,folder:leaf,metadata:metaFile,lesson,starter:typeof meta.challenge?.starterFile==='string'?path.resolve(leaf,meta.challenge.starterFile):null});output.lessons.push(lesson);
    }
    course.chapters.push(output);
  }
  const all=course.chapters.flatMap(c=>c.lessons);
  const seenInCatalog = new Set();
  for (const [listedId, location] of locations) {
    const before = location.lesson.prerequisites;
    for (const id of Array.isArray(before) ? before : []) {
      if (!lessonIds.has(id) || id === listedId) errors.push(`${label(location.metadata)}.prerequisites: 依赖不合法 ${id}`);
      else if (!seenInCatalog.has(id)) errors.push(`${label(location.metadata)}.prerequisites: 完整目录需要先学习 ${id}`);
    }
    seenInCatalog.add(listedId);
  }
  const byId=new Map(all.map(lesson=>[lesson.id,lesson]));
  const visited=new Set(),visiting=new Set();
  function visit(id){if(visiting.has(id)){errors.push(`${id}.prerequisites: 依赖循环`);return;}if(visited.has(id))return;visiting.add(id);const before=byId.get(id)?.prerequisites;for(const next of Array.isArray(before)?before:[])visit(next);visiting.delete(id);visited.add(id);}
  all.forEach(lesson=>visit(lesson.id));
  const pathIds=new Set();
  const essentials = course.learningPaths.find(route => route?.id === 'essentials')?.lessonIds;
  const learnedOnEssentials = new Set(Array.isArray(essentials) ? essentials : []);
  for(const [index,route] of course.learningPaths.entries()){
    if(!plain(route)){errors.push(`content/course.json.learningPaths[${index}]: 应为对象`);continue;}
    if(!route.id||pathIds.has(route.id)||route.id==='all')errors.push(`content/course.json.learningPaths[${index}].id: 路线ID不合法或重复`);pathIds.add(route.id);
    if(!route.title||!route.description||!Array.isArray(route.lessonIds)||!route.lessonIds.length)errors.push(`content/course.json.learningPaths[${index}]: 需要标题、说明和知识点顺序`);
    const ids = Array.isArray(route.lessonIds) ? route.lessonIds : [];
    const onRoute = new Set(ids);
    const seen = new Set();
    const usesEssentials = route.id === 'library' || route.id === 'frontier';
    const field = `content/course.json.learningPaths[${index}].lessonIds`;
    for (const id of ids) {
      if (!lessonIds.has(id) || seen.has(id)) errors.push(`${field}: 不存在或重复 ${id}`);
      const before = locations.get(id)?.lesson.prerequisites;
      for (const required of Array.isArray(before) ? before : []) {
        const outsideRoute = usesEssentials && !onRoute.has(required) && learnedOnEssentials.has(required);
        if (!seen.has(required) && !outsideRoute) errors.push(`${field}: ${id} 需要先学习 ${required}`);
      }
      seen.add(id);
    }
  }
  return {course,errors,locations,inputs};
}

export function renderCourse(course, baselines) {
  const catalog=['# 完整 C++ 互动教程大纲','',`${course.sections.length} 个主题、${course.chapters.length} 章、${course.chapters.flatMap(c=>c.lessons).length} 个知识点。`,''];
  if (course.learningPaths.length) {
    catalog.push('## 学习路线', '', '在网页目录顶部选择路线。先读「基础起步」，也可以直接进入包含基础部分的「入门主线」。课程启动方法见[课程入口](README.md#打开网页)。', '');
    for (const route of course.learningPaths) {
      catalog.push(`- **${route.title}**（${route.lessonIds.length} 节）。${route.description}`);
    }
    catalog.push('');
  }
  for (const section of course.sections) {
    catalog.push(`## ${section.title}`, '');
    for (const [chapterIndex, chapter] of course.chapters.entries()) {
      if (chapter.section !== section.id) continue;
      const { chapterNumber } = lessonAddress(chapterIndex, 0);
      catalog.push(`### ${chapterNumber}. ${chapter.title}`, '', chapter.summary, '');
      for (const [lessonIndex, lesson] of chapter.lessons.entries()) {
        const { number, hash } = lessonAddress(chapterIndex, lessonIndex);
        const challenge = lesson.challenge ? ' · 综合练习' : '';
        catalog.push(`- [${lesson.title}](index.html${hash}) · \`${number}\` · 最低 C++${lesson.standard}${challenge}`);
      }
      catalog.push('');
    }
  }
  return {curriculum:'globalThis.CppCourse = '+JSON.stringify(course,null,2)+';\n',baselines:'globalThis.CppDraftBaselines = '+JSON.stringify(baselines,null,2)+';\n',catalog:catalog.join('\n')+'\n'};
}

export function loadBaselines(root) {
  const file=path.join(root,'content/legacy-drafts.json');
  if (!fs.existsSync(file)) return {};
  let value;
  try { value = JSON.parse(fs.readFileSync(file,'utf8')); }
  catch (error) { throw new Error(`content/legacy-drafts.json: JSON 格式错误，${error.message}`); }
  if (!plain(value)) throw new Error('content/legacy-drafts.json: 应为知识点 ID 到源码数组的对象');
  for (const [id, sources] of Object.entries(value)) {
    if (!/^[a-z][a-z0-9-]*$/.test(id) || !Array.isArray(sources) || !sources.every(source => typeof source === 'string')) {
      throw new Error(`content/legacy-drafts.json.${id}: 应为源码字符串数组，键必须是知识点 ID`);
    }
  }
  // 归档可以包含已移除课时；不得按当前清单过滤历史草稿。
  return value;
}

function fileTree(root, relative) {
  const folder = path.join(root, relative);
  return fs.readdirSync(folder, {withFileTypes:true}).sort((a,b) => a.name < b.name ? -1 : a.name > b.name ? 1 : 0).flatMap(item => {
    const name = path.posix.join(relative, item.name);
    return item.isDirectory() ? fileTree(root, name) : [[name, fs.readFileSync(path.join(root, name))]];
  });
}

function assetDigest(entries) {
  const hash = crypto.createHash('sha256');
  for (const [name, bytes] of entries) {
    hash.update(name); hash.update('\0'); hash.update(String(bytes.length)); hash.update('\0'); hash.update(bytes);
  }
  return hash.digest('hex').slice(0,12);
}

function assetVersions(root) {
  return {
    monaco: assetDigest(fileTree(root, 'vendor/monaco')),
    formatter: assetDigest([
      ['format-worker.js', fs.readFileSync(path.join(root,'format-worker.js'))],
      ['.clang-format', fs.readFileSync(path.join(root,'.clang-format'))],
      ['scripts/cpp-source.mjs', fs.readFileSync(path.join(root,'scripts/cpp-source.mjs'))],
      ...fileTree(root, 'vendor/clang-format'),
    ]),
  };
}

const quizHistoryName = 'content/quiz-history.json';
function oldQuizHistory(root) {
  const history = new Map(), file = path.join(root,'curriculum.js');
  if (!fs.existsSync(file)) return history;
  const context = {};
  try { vm.runInNewContext(fs.readFileSync(file,'utf8'),context,{timeout:1000}); } catch { return history; }
  const chapters = context.CppCourse?.chapters;
  if (!Array.isArray(chapters)) return history;
  for (const chapter of chapters) for (const lesson of Array.isArray(chapter?.lessons) ? chapter.lessons : []) {
    if (!plain(lesson) || typeof lesson.id !== 'string' || !plain(lesson.quiz) || typeof lesson.quiz.question !== 'string' || !lesson.quiz.question.trim() || typeof lesson.quiz.explanation !== 'string' || !lesson.quiz.explanation.trim() || !Array.isArray(lesson.quiz.options) || lesson.quiz.options.length < 2 || !lesson.quiz.options.every(option => typeof option === 'string' && option.trim()) || !Number.isInteger(lesson.quiz.correct) || lesson.quiz.correct < 0 || lesson.quiz.correct >= lesson.quiz.options.length) continue;
    const revision = lesson.quizRevision ?? 1;
    if (Number.isInteger(revision) && revision >= 1) history.set(lesson.id, {revision, signature:digest(JSON.stringify(lesson.quiz))});
  }
  return history;
}

function quizHistory(root) {
  const history = oldQuizHistory(root), file=path.join(root,quizHistoryName);
  if (!fs.existsSync(file)) return history;
  let value;
  try { value = JSON.parse(fs.readFileSync(file,'utf8')); }
  catch (error) { throw new Error(`${quizHistoryName}: JSON 格式错误，${error.message}`); }
  if (!plain(value)) throw new Error(`${quizHistoryName}: 应为题目版本历史对象`);
  for (const [id, entry] of Object.entries(value)) {
    if (!/^[a-z][a-z0-9-]*$/.test(id) || !plain(entry) || !Number.isInteger(entry.revision) || entry.revision < 1 || typeof entry.signature !== 'string' || !/^[a-f0-9]{64}$/.test(entry.signature)) throw new Error(`${quizHistoryName}.${id}: 版本或题目摘要不合法，不可丢弃历史后重建`);
    if (!history.has(id) || entry.revision >= history.get(id).revision) history.set(id, entry);
  }
  return history;
}

function updatedQuizHistory(root, course) {
  const history = quizHistory(root);
  for (const lesson of course.chapters.flatMap(chapter => chapter.lessons)) history.set(lesson.id, {revision:lesson.quizRevision ?? 1, signature:digest(JSON.stringify(lesson.quiz))});
  // 保留已经移除课时的最高版本，避免相同 ID 再次出现时重用旧版本。
  return Object.fromEntries([...history].sort(([a],[b]) => a < b ? -1 : a > b ? 1 : 0));
}

function changedGeneratedFiles(root, result) {
  let index = fs.readFileSync(path.join(root, 'index.html'), 'utf8');
  const versions = assetVersions(root);
  const bootstrap = `<script id="cpp-asset-versions">globalThis.CppAssetVersions = ${JSON.stringify(versions)};</script>`;
  const existing = /<script id="cpp-asset-versions">[\s\S]*?<\/script>/;
  index = existing.test(index) ? index.replace(existing, bootstrap) : index.replace(/(?=<script src=)/, bootstrap);
  const names = ['curriculum.js','source-focus.js','draft-state.js','learning.js','study-state.js','challenges.js','runner.js','syntax-check.js','vendor/monaco/loader.js','editor.js','app.js'];
  for (const name of names) {
    let source = name === 'curriculum.js' ? result.curriculum : fs.readFileSync(path.join(root,name));
    if (name === 'draft-state.js') source = source + '\n' + result.baselines;
    if (name === 'editor.js') source = source + '\n' + JSON.stringify(versions);
    if (name === 'vendor/monaco/loader.js') source = source + '\n' + versions.monaco;
    const escaped = name.replace(/[.*+?^${}()|[\]\\]/g,'\\$&');
    const tag = new RegExp(`<script src="${escaped}(?:\\?v=[a-f0-9]+)?"></script>`);
    if (!tag.test(index)) throw new Error(`index.html: 缺少 ${name} 入口`);
    index = index.replace(tag, `<script src="${name}?v=${digest(source).slice(0,12)}"></script>`);
  }
  const css = /href="style\.css(?:\?v=[a-f0-9]+)?"/;
  if (!css.test(index)) throw new Error('index.html: 缺少 style.css 入口');
  index = index.replace(css,`href="style.css?v=${digest(fs.readFileSync(path.join(root,'style.css'))).slice(0,12)}"`);
  // 只生成薄包装；官方 vendor 文件和许可证保持原样。
  const wrapper = '// Derived from vendor/clang-format/clang-format-web.js; license: ../vendor/clang-format/LICENSE\n'
    + fs.readFileSync(path.join(root,'vendor/clang-format/clang-format-web.js'),'utf8')
      .replace(/(["'])\.\/(clang-format(?:-binding)?\.js)\1/g, (_, quote, module) => `${quote}../vendor/clang-format/${module}?v=${versions.formatter}${quote}`);
  const context = {};
  vm.runInNewContext(result.curriculum, context);
  const course = context.CppCourse;
  const revisionErrors = validateQuizRevisions(root, course);
  if (revisionErrors.length) throw new Error(revisionErrors.join('\n'));
  const files = {
    'curriculum.js': result.curriculum,
    'draft-baselines.js': result.baselines,
    'CATALOG.md': result.catalog,
    'index.html': index,
    'generated/clang-format-web.js': wrapper,
    [quizHistoryName]: jsonText(updatedQuizHistory(root, course)),
  };
  return Object.entries(files).filter(([name, text]) => {
    const file = path.join(root, name);
    return !fs.existsSync(file) || fs.readFileSync(file, 'utf8') !== text;
  });
}

export function compareGenerated(root, result) {
  return changedGeneratedFiles(root, result).map(([name]) => name);
}

export function writeGenerated(root, result) {
  for (const [name, text] of changedGeneratedFiles(root, result)) {
    const file = path.join(root,name);
    fs.mkdirSync(path.dirname(file),{recursive:true});
    fs.writeFileSync(file,text);
  }
}

export function validateQuizRevisions(root, course) {
  const errors=[];
  let history;
  try { history=quizHistory(root); } catch (error) { return [error.message]; }
  for (const chapter of Array.isArray(course?.chapters) ? course.chapters : []) for (const lesson of Array.isArray(chapter?.lessons) ? chapter.lessons : []) {
    if (!plain(lesson?.quiz)) { errors.push(`${lesson?.id ?? 'lesson'}.quiz: 需要题目对象`); continue; }
    const prior = history.get(lesson?.id);
    if (!prior) continue;
    const revision=lesson.quizRevision??1;
    if (revision < prior.revision) errors.push(`${lesson.id}.quizRevision: 版本不能回退（历史最高 ${prior.revision}）`);
    else if (digest(JSON.stringify(lesson.quiz)) !== prior.signature && revision <= prior.revision) errors.push(`${lesson.id}.quizRevision: 题目已修改，请递增版本（当前 ${prior.revision}）`);
  }
  return errors;
}
