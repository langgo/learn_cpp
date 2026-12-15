import torch
from torch import nn

weight = nn.Parameter(torch.tensor(2.))
table = nn.Embedding(2, 1, sparse=True)
with torch.no_grad():
    table.weight.fill_(1.)
optimizer = torch.optim.Adam([{"params": [weight]}, {"params": [table.weight]}],
                             lr=.25, foreach=False, fused=False)
(weight + table(torch.tensor([0])).sum()).backward()
preflight = True
try:
    if preflight and any(p.grad is not None and p.grad.layout != torch.strided
                         for group in optimizer.param_groups for p in group["params"]):
        print("预检拒绝梯度布局")
    else:
        optimizer.step()
except RuntimeError as error:
    if preflight or "sparse gradients" not in str(error):
        raise
    print("步进途中拒绝", type(error).__name__)
print("权重", weight.item(), table.weight.tolist())
state = optimizer.state.get(weight)
print("已有状态个数和第一组步数", len(optimizer.state),
      None if state is None else int(state["step"].item()))
