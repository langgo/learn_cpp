(() => {
  'use strict';
  function matches(result,expected) { return result.status==='success'&&!result.timedOut&&!result.truncated&&String(result.output ?? '').trimEnd()===expected.trimEnd(); }
  function ensureActive(signal) { if(signal?.aborted){const error=new Error('验收已取消');error.name='AbortError';throw error;} }
  async function verify(snapshot,execute,{signal,onResult}={}) {
    const results=[];
    for(const test of snapshot.cases){
      ensureActive(signal);const result=await execute(test,snapshot,signal);ensureActive(signal);
      const item={label:test.label,passed:matches(result,test.output),output:result.output ?? '',expected:test.output,status:result.status,diagnostics:result.diagnostics ?? ''};
      results.push(item);onResult?.(item,results.length);
      if(result.status==='compile-error'||result.status==='not-executed'||result.status==='incomplete'||result.timedOut||result.truncated)break;
    }
    return {results,passed:results.filter(item=>item.passed).length,total:snapshot.cases.length};
  }
  globalThis.CppChallenges={matches,verify};
})();
