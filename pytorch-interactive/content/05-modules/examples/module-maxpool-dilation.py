import torch
from torch import nn

x = torch.tensor([[[1., 50., 3., 60., 2., 70., 5.]]])
pool = nn.MaxPool1d(kernel_size=3, stride=2, dilation=2, return_indices=True)
peaks, indices = pool(x)
print("峰值", peaks.tolist())
print("原序列位置", indices.tolist())
