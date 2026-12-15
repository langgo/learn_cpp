import torch
from torch import nn

layer = nn.Conv1d(4, 4, 3, padding=1, groups=2, bias=False)
initialization_groups = layer.groups
nn.init.dirac_(layer.weight, groups=initialization_groups)
signal = torch.tensor([[[1., 2.], [3., 4.], [5., 6.], [7., 8.]]])
result = layer(signal)
print("输出", result[0].tolist())
print("逐通道原样通过", torch.equal(signal, result))
