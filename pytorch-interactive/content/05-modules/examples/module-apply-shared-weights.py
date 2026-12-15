import torch
from torch import nn

model = nn.Sequential(nn.Linear(1, 1, bias=False), nn.Linear(1, 1, bias=False))
model[1].weight = model[0].weight
per_module = False

def nudge(layer):
    if isinstance(layer, nn.Linear):
        layer.weight.add_(1.)

with torch.no_grad():
    model[0].weight.zero_()
    if per_module:
        model.apply(nudge)
    else:
        for weight in model.parameters():
            weight.add_(1.)

print("仍共享", model[0].weight is model[1].weight)
print("共享值", model[0].weight.item())
