const bootTimeout = 45_000;
const executeTimeout = 10_000;

export class PythonRuntime {
  #worker;
  #ready;
  #pending = new Map();
  #nextId = 0;

  start() {
    if (this.#ready) return this.#ready;
    const worker = new Worker(new URL('./python-worker.js', import.meta.url), {type: 'module'});
    this.#worker = worker;
    worker.onmessage = ({data}) => {
      const request = this.#pending.get(data.id);
      if (!request) return;
      this.#pending.delete(data.id);
      clearTimeout(request.timer);
      if (data.error) request.reject(new Error(data.error));
      else request.resolve(data);
    };
    worker.onerror = () => this.#stop(new Error('浏览器运行器加载失败。'));
    this.#ready = this.#send({action: 'start'}, bootTimeout).catch(error => {
      if (this.#worker === worker) this.#stop(error);
      throw error;
    });
    return this.#ready;
  }

  async request(action, code, input = '') {
    const workerReady = this.start();
    await workerReady;
    if (workerReady !== this.#ready) throw new DOMException('请求已取消', 'AbortError');
    return this.#send({action, code, input}, executeTimeout);
  }

  cancel() {
    this.#stop(new DOMException('请求已取消', 'AbortError'));
  }

  #send(payload, timeout) {
    const id = ++this.#nextId;
    return new Promise((resolve, reject) => {
      const timer = setTimeout(() => this.#stop(new Error('请求超时，已停止本次执行。')), timeout);
      this.#pending.set(id, {resolve, reject, timer});
      this.#worker.postMessage({...payload, id});
    });
  }

  #stop(error) {
    this.#worker?.terminate();
    this.#worker = undefined;
    this.#ready = undefined;
    for (const {timer, reject} of this.#pending.values()) {
      clearTimeout(timer);
      reject(error);
    }
    this.#pending.clear();
  }
}
