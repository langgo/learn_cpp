# 浏览器运行时依赖

截至 2026-12-12，NumPy 上游最新稳定版为 2.5.5。网页使用最新稳定发行的 Pyodide 314.0.8，随包提供 Python 3.14.2 和面向其 WebAssembly ABI 的 NumPy 2.4.6。PyPI 的 NumPy 2.5.5 发布文件目前没有这一浏览器目标的 wheel。本机另外实跑 NumPy 2.5.5，核对课件在上游稳定版的行为。[NumPy 2.5.5 发布](https://pypi.org/project/numpy/2.5.5/) · [Pyodide 314.0.8 发行](https://github.com/pyodide/pyodide/releases/tag/314.0.8) · [Pyodide 包清单](https://pyodide.org/en/stable/usage/packages-in-pyodide.html)

最初固定 NumPy 2.0.2 是为了采用 Pyodide 0.27.7 已验证的官方运行时组合。现在 `runtime.json` 记录选用的版本、发布文件名和 SHA-256，`scripts/fetch_runtime.py` 下载至本目录的版本化子目录 `pyodide/314.0.8/`。首次准备需访问 jsDelivr，网页运行阶段从本地 HTTP 服务加载文件。[发行包锁文件](https://cdn.jsdelivr.net/pyodide/v314.0.8/full/pyodide-lock.json)

Pyodide 使用 MPL-2.0，NumPy 使用 BSD-3-Clause，CPython runtime 使用 Python Software Foundation 许可证。NumPy wheel 内含 NumPy 与所捆绑库的许可声明，分发时保留完整 wheel 及上游许可信息。[Pyodide 许可证](https://github.com/pyodide/pyodide/blob/314.0.8/LICENSE) · [NumPy 许可证](https://github.com/numpy/numpy/blob/v2.4.6/LICENSE.txt) · [Python 许可证](https://docs.python.org/3.14/license.html)
