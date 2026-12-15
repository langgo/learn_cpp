import torch
from torch.utils.checkpoint import checkpoint

visits = 0
def score(x, w):
    global visits
    visits += 1
    return (x * w).square().sin().square()

x = torch.tensor([-1., 0., 0.5, 2.], requires_grad=True)
w = torch.tensor(1.5, requires_grad=True)
sizes = []
def record(value):
    sizes.append(value.numel())
    return value

recompute = True
with torch.autograd.graph.saved_tensors_hooks(record, lambda value: value):
    result = checkpoint(score, x, w, use_reentrant=False) if recompute else score(x, w)
before = visits
result.sum().backward()
print("首轮前向保存元素数", sum(sizes))
print("进入次数", before, visits)
print("评分和两份梯度", [round(v, 5) for v in result.tolist()],
      [round(v, 5) for v in x.grad.tolist()], round(w.grad.item(), 5))
