import torch
from torch import nn

pool = nn.AdaptiveAvgPool1d(2)
long = torch.tensor([1.0, 2.0, 3.0, 4.0, 5.0])
short = torch.tensor([1.0, 2.0, 3.0, 4.0])

for values in (long, short):
    length = values.numel()
    windows = [(i * length // 2, ((i + 1) * length + 1) // 2) for i in range(2)]
    print("区间", windows)
    print("均值", pool(values[None, None, :]).flatten().tolist())
