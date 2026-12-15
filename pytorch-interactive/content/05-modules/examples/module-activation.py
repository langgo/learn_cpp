import torch
from torch import nn

model = nn.Sequential(nn.Linear(2, 2, bias=False), nn.ReLU())
with torch.no_grad():
    model[0].weight.copy_(torch.tensor([[1.0, 0.0], [0.0, 2.0]]))

x = torch.tensor([[-2.0, 3.0]])
print(model[0](x).tolist())
print(model(x).tolist())
