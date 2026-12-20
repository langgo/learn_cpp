(() => {
  'use strict';
  const clean = text => String(text ?? '').replace(/\x1b\[[0-?]*[ -/]*[@-~]/g, '');
  const join = items => (items ?? []).map(item => clean(item.text)).join('\n');
  const isObject = value => value !== null && typeof value === 'object' && !Array.isArray(value);
  const validLines = items => items === undefined || (Array.isArray(items) && items.every(item => isObject(item) && typeof item.text === 'string'));
  function validStage(stage) {
    return isObject(stage) && Number.isInteger(stage.code)
      && validLines(stage.stdout) && validLines(stage.stderr)
      && ['timedOut', 'truncated'].every(key => stage[key] === undefined || typeof stage[key] === 'boolean');
  }
  function makeRequest(source, stdin = '', flags = '') {
    return {
      source,
      lang: 'c++',
      allowStoreCodeDebug: false,
      options: {
        userArguments: `-std=c++26 -Wall -Wextra -pedantic -pthread ${flags}`.trim(),
        compilerOptions: { executorRequest: true },
        filters: { execute: true },
        executeParameters: { args: [], stdin },
      },
    };
  }
  function makeCheckRequest(source, flags = '') {
    const request = makeRequest(source, '', flags);
    request.options.userArguments += ' -fsyntax-only';
    request.options.compilerOptions = { executorRequest:false, skipAsm:true };
    request.options.filters.execute = false;
    return request;
  }
  function diagnosticMarkers(items) {
    const seen = new Set(), markers = [];
    for (const item of items) {
      const tag = item.tag;
      if (!isObject(tag) || !Number.isInteger(tag.line) || tag.line < 1) continue;
      if (tag.file !== undefined && (typeof tag.file !== 'string' || !['example.cpp', 'main.cpp', '<source>', '<stdin>'].includes(tag.file.split(/[\\/]/).pop()))) continue;
      const message = clean(tag.text || item.text);
      const severity = tag.severity === 3 || /^(fatal )?error:/.test(message) ? 'error' : tag.severity === 2 || /^warning:/.test(message) ? 'warning' : 'info';
      const marker = { line:tag.line, column:Number.isInteger(tag.column) && tag.column > 0 ? tag.column : 1, message, severity };
      if (Number.isInteger(tag.endColumn) && tag.endColumn > marker.column) marker.endColumn = tag.endColumn;
      const key = JSON.stringify(marker);
      if (!seen.has(key)) { seen.add(key); markers.push(marker); }
    }
    return markers;
  }
  function parseCheckResult(data) {
    if (!validStage(data)) return { status:'incomplete', diagnostics:'编译服务响应不完整或格式无效，请重试。', markers:[], lines:[], compilerExitCode:null };
    const diagnostics = data.stderr ?? [];
    const markers = diagnosticMarkers(diagnostics);
    return {
      status: data.timedOut || data.truncated || !Number.isInteger(data.code) ? 'incomplete' : data.code === 0 ? 'passed' : 'failed',
      diagnostics:join(diagnostics), markers,
      lines:[...new Set(markers.map(marker => marker.line))],
      compilerExitCode:data.code,
    };
  }
  function parseResult(data) {
    const nested = isObject(data) && Object.hasOwn(data, 'execResult');
    const execution = nested ? data.execResult : data;
    const hasBuild = isObject(data) && Object.hasOwn(data, 'buildResult');
    const build = hasBuild ? data.buildResult : nested ? data : null;
    if (!validStage(execution) || typeof execution.didExecute !== 'boolean' || ((hasBuild || nested) && !validStage(build))) {
      return { status:'incomplete', output:'', diagnostics:'编译服务响应不完整或格式无效，请重试。', exitCode:null, lines:[], markers:[], timedOut:false, truncated:false };
    }
    const diagnosticItems = [...(build?.stderr ?? []), ...(execution.stderr ?? [])];
    const diagnostics = [...new Set(diagnosticItems.map(item => clean(item.text)))].join('\n');
    const buildFailed = build ? build.code !== 0 : !execution.didExecute && data.code !== 0;
    const timedOut = Boolean(build?.timedOut || execution.timedOut);
    const truncated = Boolean(build?.truncated || execution.truncated);
    const markers = diagnosticMarkers(diagnosticItems);
    return {
      status: timedOut || truncated ? 'incomplete' : buildFailed ? 'compile-error' : !execution.didExecute ? 'not-executed' : execution.code === 0 ? 'success' : 'runtime-error',
      output: join(execution.stdout),
      diagnostics,
      exitCode: execution.didExecute ? execution.code : null,
      lines: [...new Set(markers.map(marker => marker.line))],
      markers, timedOut, truncated,
    };
  }
  async function request(payload, compiler, signal) {
    const response = await fetch(`https://godbolt.org/api/compiler/${encodeURIComponent(compiler)}/compile`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json', Accept: 'application/json' },
      body: JSON.stringify(payload),
      signal,
    });
    if (!response.ok) throw new Error(`编译服务返回 HTTP ${response.status}。稍后重试，或使用下方的 Compiler Explorer 入口。`);
    return response.json();
  }
  async function run(source, stdin, flags, compiler, signal) {
    return parseResult(await request(makeRequest(source, stdin, flags), compiler, signal));
  }
  async function check(source, flags, compiler, signal) {
    return parseCheckResult(await request(makeCheckRequest(source, flags), compiler, signal));
  }
  globalThis.CppRunner = { makeRequest, makeCheckRequest, parseResult, parseCheckResult, run, check };
})();
