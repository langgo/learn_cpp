import torch
from torch import nn

layer = nn.Conv1d(4, 4, kernel_size=1, groups=2, bias=False)
with torch.no_grad():
    layer.weight.copy_(torch.arange(1.0, 9.0).reshape(4, 2, 1))
signal = torch.tensor([[[1.0, 2.0], [3.0, 4.0], [0.0, 0.0], [0.0, 0.0]]])
print(tuple(layer.weight.shape))
print(layer(signal).tolist())
