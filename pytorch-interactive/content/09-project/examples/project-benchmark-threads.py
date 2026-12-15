import torch
from torch.utils.benchmark import Timer

torch.set_num_threads(2)
observed = []
probe = Timer("seen.append(get_threads())", globals={
    "seen": observed, "get_threads": torch.get_num_threads,
})
probe.timeit(1)
print("计时期间", sorted(set(observed)))
print("测完后", torch.get_num_threads())

x = torch.tensor([[1., 2.], [3., 4.]])
w = torch.tensor([2., -1.])
with torch.inference_mode():
    torch.testing.assert_close(torch.stack([row @ w for row in x]), x @ w)
    measurement = Timer("x @ w", globals={"x": x, "w": w}, num_threads=2).timeit(1)
print("输出一致，计时完成", measurement.number_per_run)
