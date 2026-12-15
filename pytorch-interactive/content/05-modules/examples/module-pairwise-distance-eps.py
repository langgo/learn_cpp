import torch
from torch import nn

first = torch.tensor([[1., 1.], [2., 0.]])
second = torch.tensor([[1., 1.], [0., 0.]])
distance = nn.PairwiseDistance(p=2, eps=0.25)
use_eps = True
if use_eps:
    forward = distance(first, second)
    reverse = distance(second, first)
else:
    forward = torch.linalg.vector_norm(first - second, dim=-1)
    reverse = torch.linalg.vector_norm(second - first, dim=-1)
print("正序", [round(v, 4) for v in forward.tolist()])
print("反序", [round(v, 4) for v in reverse.tolist()])
