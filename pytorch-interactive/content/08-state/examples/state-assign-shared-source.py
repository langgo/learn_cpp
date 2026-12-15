import torch
from torch import nn

loaded = {"weight": torch.tensor([[3.]])}
baseline = nn.Linear(1, 1, bias=False)
candidate = nn.Linear(1, 1, bias=False)
use_assign = True
for model in (baseline, candidate):
    model.load_state_dict(loaded, assign=use_assign)

print("同一个参数对象", baseline.weight is candidate.weight)
pointers = {value.data_ptr() for value in
            (baseline.weight, candidate.weight, loaded["weight"])}
print("不同起始地址数", len(pointers))

# 优化器在载入之后取得候选的参数。
step = torch.optim.SGD(candidate.parameters(), lr=0.5)
candidate(torch.ones(1, 1)).sum().backward()
step.step()
print("基线、候选和来源",
      [value.item() for value in (baseline.weight, candidate.weight, loaded["weight"])])
