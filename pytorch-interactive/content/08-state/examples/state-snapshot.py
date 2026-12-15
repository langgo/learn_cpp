from copy import deepcopy

import torch
from torch import nn

model = nn.Linear(1, 1, bias=False)
with torch.no_grad():
    model.weight.fill_(2.0)

live_state = model.state_dict()
best_state = deepcopy(live_state)

with torch.no_grad():
    model.weight.fill_(5.0)

print("模型当前权重:", model.weight.item())
print("直接取出的权重:", live_state["weight"].item())
print("保留的最佳权重:", best_state["weight"].item())
