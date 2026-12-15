import torch
from torch import nn
from torch.nn.utils import parametrize


class Square(nn.Module):
    def forward(self, raw):
        return raw.square()


class SquareWithInverse(Square):
    def right_inverse(self, value):
        return value.sqrt()


layer = nn.Linear(1, 1, bias=False)
with torch.no_grad():
    layer.weight.fill_(2.)
use_inverse = True
rule = SquareWithInverse() if use_inverse else Square()
parametrize.register_parametrization(layer, "weight", rule)
x = torch.tensor([[3.]])
print("注册后", round(layer.parametrizations.weight.original.item(), 6),
      round(layer.weight.item(), 6), round(layer(x).item(), 6))
if use_inverse:
    with torch.no_grad():
        layer.weight = torch.tensor([[9.]])
    print("赋值后", layer.parametrizations.weight.original.item(),
          layer.weight.item(), layer(x).item())
