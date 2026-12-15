const timeout = 25_000;

export class PythonRuntime {
  #active;
  #version;

  async start() {
    if (!this.#version) {
      const response = await fetch('./api/status', {signal: AbortSignal.timeout(5000)});
      if (!response.ok) throw new Error('无法连接本机 PyTorch 服务。');
      this.#version = await response.json();
    }
    return this.#version;
  }

  async request(action, code, input = '') {
    if (action === 'check') return this.#post(action, {code}, AbortSignal.timeout(5000));
    const run = {id: crypto.randomUUID(), controller: new AbortController()};
    this.#active = run;
    const timer = setTimeout(() => this.#cancel(run), timeout);
    try {
      return await this.#post('run', {id: run.id, code, input}, run.controller.signal);
    } finally {
      if (this.#active === run) this.#active = undefined;
      clearTimeout(timer);
    }
  }

  cancel() {
    if (this.#active) this.#cancel(this.#active);
  }

  #cancel(run) {
    run.controller.abort();
    this.#post('cancel', {id: run.id}, AbortSignal.timeout(5000)).catch(() => {});
  }

  async #post(action, data, signal) {
    const response = await fetch('./api/' + action, {
      method: 'POST', headers: {'Content-Type': 'application/json'},
      body: JSON.stringify(data), signal,
    });
    const result = await response.json();
    if (!response.ok) throw new Error(result.error || '本机服务请求失败。');
    return result;
  }
}
