import torch
from torch import nn

head = nn.LazyLinear(2).eval()
with torch.no_grad():
    first = head(torch.zeros(1, 3))
    print(tuple(head.weight.shape), tuple(first.shape))
    actual = head(torch.zeros(4, 7, 3))
    print(tuple(actual.shape))
