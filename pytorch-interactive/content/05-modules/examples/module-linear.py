import torch
from torch import nn

layer = nn.Linear(in_features=3, out_features=2)
x = torch.ones(4, 3)
y = layer(x)

print(tuple(x.shape))
print(tuple(y.shape))
