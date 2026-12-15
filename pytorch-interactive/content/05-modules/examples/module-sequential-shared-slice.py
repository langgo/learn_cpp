from copy import deepcopy

import torch
from torch import nn

model = nn.Sequential(nn.Linear(1, 1, bias=False), nn.Linear(1, 1, bias=False))
with torch.no_grad():
    model[0].weight.fill_(2.)
    model[1].weight.fill_(3.)

independent = True
extractor = deepcopy(model[:1]) if independent else model[:1]
with torch.no_grad():
    extractor[0].weight.fill_(4.)
extractor.requires_grad_(False)

x = torch.tensor([[1.]])
print("同一个子层", extractor[0] is model[0])
print("子层和全模型", extractor(x).item(), model(x).item())
print("原第一层求导", model[0].weight.requires_grad)
