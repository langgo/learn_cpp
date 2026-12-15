from copy import deepcopy
import torch
from torch import nn

def create():
    module = nn.Linear(1, 1)
    with torch.no_grad():
        module.weight.fill_(1.0)
        module.bias.fill_(2.0)
    return module

live = create()
state = {"weight": torch.tensor([[7.0]]), "old_bias": torch.tensor([9.0])}
value = torch.tensor([[3.0]])
print(live(value).item())
try:
    live.load_state_dict(state, strict=True)
except RuntimeError:
    print("严格加载失败")
print(live.weight.item(), live.bias.item(), live(value).item())

live = create()
candidate = deepcopy(live)
try:
    candidate.load_state_dict(state, strict=True)
except RuntimeError:
    print("继续使用当前模型")
else:
    live = candidate
print(live(value).item())
