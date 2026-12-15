import torch
from torch import nn

layer = nn.Linear(1, 1)
with torch.no_grad():
    layer.weight.fill_(2.)
    layer.bias.fill_(5.)
x = torch.tensor([[3.]])
overrides = {"weight": torch.tensor([[4.]])}
strict = False

print("原调用", layer(x).item())
result = torch.func.functional_call(layer, overrides, (x,), strict=strict)
print("用临时参数", result.item())
print("之后普通调用", layer(x).item())
