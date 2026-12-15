import torch
from torch import nn

model = nn.Sequential(nn.ReLU(), nn.Linear(2, 1, bias=False))
with torch.no_grad():
    model[1].weight.copy_(torch.tensor([[1., 2.]]))

def propose(layer):
    return nn.Identity() if isinstance(layer, nn.ReLU) else layer


result = model.apply(propose)
replace_slot = False
if replace_slot:
    model[0] = nn.Identity()
print("apply 返回原模型", result is model)
print("首层", type(model[0]).__name__)
print("分数", model(torch.tensor([-2., 3.])).item())
