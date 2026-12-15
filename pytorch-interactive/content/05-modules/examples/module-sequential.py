import torch
from torch import nn

model = nn.Sequential(nn.Flatten(start_dim=1), nn.Linear(4, 2))
x = torch.ones(2, 2, 2)
print(tuple(model(x).shape))
