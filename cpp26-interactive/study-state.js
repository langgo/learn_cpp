(() => {
  'use strict';
  const plain=value=>value && typeof value==='object' && !Array.isArray(value);
  function answerChoice(answer, lesson) {
    const revision = lesson.quizRevision ?? 1;
    const choice = typeof answer === 'number' && revision === 1 ? answer :
      plain(answer) && answer.revision === revision ? answer.choice : undefined;
    return Number.isInteger(choice) && choice >= 0 && choice < lesson.quiz.options.length ? choice : undefined;
  }

  function createStore(storage, key, lessons) {
    const device = typeof storage === 'function' ? storage : () => storage;
    const prefix = `${key}:`;
    const known = new Map(lessons.map(lesson => [lesson.id, lesson]));
    const settingNames = new Set(['last', 'dark', 'autoSyntax', 'autoSyntaxPreferenceVersion', 'learningPath']);
    const groups = new Set(['completed', 'answers', 'draftCode', 'draftInput']);
    function parse(value) {
      try { return JSON.parse(value); } catch { return null; }
    }
    function read() {
      const storage = device();
      const old = parse(storage.getItem(key));
      const legacy = plain(old) ? old : {};
      const completed = new Set(Array.isArray(legacy.completed) ? legacy.completed.filter(id => known.has(id)) : []);
      const answers = Object.fromEntries(Object.entries(legacy.answers ?? {}).filter(([id]) => known.has(id)));
      const drafts = Object.fromEntries(Object.entries(legacy.drafts ?? {}).filter(([id, draft]) => known.has(id) && plain(draft)).map(([id, draft]) => [id, { ...draft }]));
      const settings = Object.fromEntries([...settingNames].filter(name => name in legacy).map(name => [name, legacy[name]]));
      for (let index = 0; index < storage.length; index++) {
        const name = storage.key(index);
        if (!name?.startsWith(prefix)) continue;
        const [group, id] = name.slice(prefix.length).split(':');
        const value = parse(storage.getItem(name));
        if (group === 'settings' && settingNames.has(id)) {
          settings[id] = value;
        } else if (known.has(id)) {
          if (group === 'completed') {
            if (value === true) completed.add(id);
            else completed.delete(id);
          } else if (group === 'answers') {
            if (value === null) delete answers[id];
            else answers[id] = value;
          } else if (group === 'draftCode' || group === 'draftInput') {
            const field = group === 'draftCode' ? 'code' : 'stdin';
            const draft = drafts[id] ??= {};
            if (typeof value === 'string') draft[field] = value;
            else delete draft[field];
          }
        }
      }
      for (const [id, draft] of Object.entries(drafts)) {
        if (draft.code === undefined && draft.stdin === undefined) delete drafts[id];
        else drafts[id] = { code:draft.code ?? known.get(id).code, stdin:draft.stdin ?? known.get(id).stdin ?? '' };
      }
      return { ...settings, completed:[...completed], answers, drafts };
    }
    function write(patch) {
      const storage = device();
      for (const [group, values] of Object.entries(patch)) {
        const allowed = group === 'settings' ? settingNames : groups.has(group) ? known : null;
        if (!allowed) continue;
        for (const [id, value] of Object.entries(values)) {
          if (allowed.has(id)) storage.setItem(`${prefix}${group}:${id}`,JSON.stringify(value ?? null));
        }
      }
    }
    return { read, write, prefix };
  }

  function encode(state) { return {kind:'cpp26-learning-backup',version:1,exportedAt:new Date().toISOString(),state}; }
  function decode(data,lessons) {
    if(!plain(data) || 'kind' in data && data.kind!=='cpp26-learning-backup' || 'version' in data && data.version!==1)throw new Error('不是支持的学习记录文件');
    const raw=data.state ?? data;
    if(!plain(raw) || !['completed','drafts','answers'].some(key=>key in raw))throw new Error('学习记录结构不完整');
    if(raw.completed!==undefined&&!Array.isArray(raw.completed))throw new Error('已学标记应为数组');
    if(raw.drafts!==undefined&&!plain(raw.drafts))throw new Error('草稿应为对象');
    if(raw.answers!==undefined&&!plain(raw.answers))throw new Error('答案应为对象');
    const known=new Map(lessons.map(lesson=>[lesson.id,lesson])),state={completed:[],drafts:{},answers:{}},ignored=[];
    for(const id of raw.completed ?? []){if(known.has(id))state.completed.push(id);else ignored.push(id);}
    state.completed=[...new Set(state.completed)];
    for(const [id,draft] of Object.entries(raw.drafts ?? {})) {
      if(!known.has(id)){ignored.push(id);continue;}
      if(!plain(draft)||typeof draft.code!=='string'||draft.code.length>1024*1024||draft.stdin!==undefined&&typeof draft.stdin!=='string')throw new Error(`${id} 的草稿或标准输入格式不正确`);
      state.drafts[id]={code:draft.code,stdin:draft.stdin ?? ''};
    }
    for(const [id,answer] of Object.entries(raw.answers ?? {})) {
      const lesson=known.get(id);if(!lesson){ignored.push(id);continue;}
      if(answerChoice(answer,lesson)!==undefined)state.answers[id]=answer;
      else ignored.push(id+' 的旧题答案');
    }
    if(typeof raw.last==='string'&&known.has(raw.last))state.last=raw.last;
    if(typeof raw.dark==='boolean')state.dark=raw.dark;
    if(typeof raw.autoSyntax==='boolean')state.autoSyntax=raw.autoSyntax;
    if(Number.isInteger(raw.autoSyntaxPreferenceVersion))state.autoSyntaxPreferenceVersion=raw.autoSyntaxPreferenceVersion;
    if(typeof raw.learningPath==='string')state.learningPath=raw.learningPath;
    return {state,ignored:[...new Set(ignored)]};
  }
  function merge(existing,incoming,lessons) {
    const known = lessons && new Map(lessons.map(lesson => [lesson.id, lesson]));
    const valid = answers => Object.fromEntries(Object.entries(answers ?? {}).filter(([id, answer]) =>
      !known || known.has(id) && answerChoice(answer,known.get(id)) !== undefined));
    return {...existing,...incoming,completed:[...new Set([...(existing.completed ?? []),...(incoming.completed ?? [])])],drafts:{...(incoming.drafts ?? {}),...(existing.drafts ?? {})},answers:{...valid(incoming.answers),...valid(existing.answers)}};
  }
  globalThis.CppStudy={encode,decode,merge,createStore,answerChoice};
})();
