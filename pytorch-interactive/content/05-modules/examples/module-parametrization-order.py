import torch
from torch import nn
from torch.nn.utils import parametrize


class Positive(nn.Module):
    def forward(self, weight):
        return weight.exp()


class RemoveDiagonal(nn.Module):
    def forward(self, weight):
        return weight - weight.diagonal().diag()


layer = nn.Linear(2, 2, bias=False, dtype=torch.float64)
with torch.no_grad():
    layer.weight.copy_(torch.tensor([[4., 2.], [3., 5.]], dtype=torch.float64).log())
transforms = [Positive(), RemoveDiagonal()]
for transform in transforms:
    parametrize.register_parametrization(layer, "weight", transform)
print("对角", layer.weight.diagonal().tolist())
print("交叉输出", layer(torch.tensor([3., 5.], dtype=torch.float64)).tolist())
