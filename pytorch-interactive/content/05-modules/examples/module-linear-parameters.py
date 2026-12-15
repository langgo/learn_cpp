import torch
from torch import nn

layer = nn.Linear(2, 1)
with torch.no_grad():
    layer.weight.copy_(torch.tensor([[2.0, 3.0]]))
    layer.bias.fill_(1.0)

x = torch.tensor([[4.0, 5.0]])
print(tuple(layer.weight.shape), tuple(layer.bias.shape))
print(layer(x).tolist())
