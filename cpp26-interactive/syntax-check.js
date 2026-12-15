(() => {
  'use strict';
  function initialAutomatic(saved) {
    return saved?.autoSyntaxPreferenceVersion === 1 && typeof saved.autoSyntax === 'boolean' ? saved.autoSyntax : true;
  }
  function create({ getSnapshot, check, onState, delay = 1200, timeout = 30000, setTimer = setTimeout, clearTimer = clearTimeout }) {
    let automatic = true, generation = 0, pendingTimer = null, timeoutTimer = null, controller = null;
    const key = snapshot => JSON.stringify([snapshot.lessonId, snapshot.source, snapshot.compiler, snapshot.flags]);
    function cancel(message = '') {
      generation++;
      if (pendingTimer !== null) clearTimer(pendingTimer);
      if (timeoutTimer !== null) clearTimer(timeoutTimer);
      pendingTimer = null; timeoutTimer = null;
      controller?.abort(); controller = null;
      onState({ status:'idle', automatic, message });
    }
    async function checkNow() {
      cancel();
      const snapshot = { ...getSnapshot() }, snapshotKey = key(snapshot), requestGeneration = generation;
      const requestController = new AbortController(); controller = requestController;
      onState({ status:'checking', automatic });
      timeoutTimer = setTimer(() => {
        if (requestGeneration !== generation) return;
        generation++; requestController.abort(); controller = null; timeoutTimer = null;
        onState({ status:'error', automatic, message:'检查超过 30 秒，已停止等待。可以重试。' });
      }, timeout);
      try {
        const result = await check(snapshot, requestController.signal);
        if (requestGeneration !== generation || key(getSnapshot()) !== snapshotKey) return;
        onState({ status:'result', automatic, result });
      } catch (error) {
        if (requestGeneration !== generation || key(getSnapshot()) !== snapshotKey) return;
        onState({ status:'error', automatic, message:error.name === 'AbortError' ? '本次检查已取消。' : error.message || '暂时无法完成检查。' });
      } finally {
        if (requestGeneration === generation) {
          if (timeoutTimer !== null) clearTimer(timeoutTimer);
          timeoutTimer = null; controller = null;
        }
      }
    }
    function changed() {
      cancel();
      if (!automatic) return;
      onState({ status:'waiting', automatic });
      pendingTimer = setTimer(() => { pendingTimer = null; checkNow(); }, delay);
    }
    function setAutomatic(enabled) { automatic = Boolean(enabled); cancel(); }
    return { changed, checkNow, cancel, setAutomatic };
  }
  globalThis.CppSyntax = { create, initialAutomatic };
})();
