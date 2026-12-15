(() => {
  'use strict';
  const archiveRevision = globalThis.document?.currentScript?.src?.match(/[?&]v=([a-f0-9]+)(?:&|$)/)?.[1];

  function migrate(drafts, lessons) {
    const result = { ...drafts };
    for (const lesson of lessons) {
      const draft = result[lesson.id];
      if (!draft || typeof draft.code !== 'string') continue;
      const archived = globalThis.CppDraftBaselines?.[lesson.id] ?? [];
      const draftText = draft.code.trimEnd();
      const matchesArchive = archived.some(code => code.trimEnd() === draftText);
      const untouched = draft.code === lesson.code || draft.code === lesson.draftBaseline?.code || draft.code === lesson.formatBaseline?.code || matchesArchive;
      if (!untouched) continue;
      const stdin = typeof draft.stdin === 'string' ? draft.stdin : lesson.stdin ?? '';
      if (stdin === (lesson.stdin ?? '')) delete result[lesson.id];
      else result[lesson.id] = { code:lesson.code, stdin };
    }
    return result;
  }
  function save(drafts, lesson, code, stdin) {
    if (code === lesson.code && stdin === (lesson.stdin ?? '')) delete drafts[lesson.id];
    else drafts[lesson.id] = { code, stdin };
  }
  let baselineRequest;
  let baselineAttempt = 0;
  function ensureBaselines() {
    if (globalThis.CppDraftBaselines) return Promise.resolve();
    if (!baselineRequest) baselineRequest = new Promise((resolve,reject) => {
      const script=document.createElement('script');script.src='./draft-baselines.js?attempt='+(++baselineAttempt);
      if (archiveRevision) script.src += '&v=' + archiveRevision;
      let settled=false;
      const fail=()=>{if(settled)return;settled=true;clearTimeout(timer);script.remove();baselineRequest=null;reject(new Error('旧原例资料加载失败或超时，原草稿已保留'));};
      const timer=setTimeout(fail,10000);
      script.onload=()=>{if(settled)return;settled=true;clearTimeout(timer);resolve();};script.onerror=fail;
      document.head.append(script);
    });
    return baselineRequest;
  }
  globalThis.CppDrafts = { migrate, save, ensureBaselines };
})();
