import torch
from torch import nn

signals = torch.tensor([[[1., 4., 2., 3.], [8., 2., 5., 9.]]])
summarize = nn.MaxPool1d(kernel_size=2, stride=2)
pooled = summarize(signals)
print(tuple(pooled.shape))
print(pooled.tolist())
