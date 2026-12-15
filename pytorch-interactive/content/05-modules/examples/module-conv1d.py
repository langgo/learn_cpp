import torch
from torch import nn

signals = torch.tensor([[[1., 2., 3., 4.]], [[5., 6., 7., 8.]]])
layer = nn.Conv1d(in_channels=1, out_channels=1, kernel_size=2, bias=False)
with torch.no_grad():
    layer.weight.fill_(1.)

result = layer(signals)
print(tuple(signals.shape), tuple(result.shape))
print(result.tolist())
