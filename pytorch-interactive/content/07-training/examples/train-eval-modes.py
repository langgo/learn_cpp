import torch
from torch import nn

model = nn.Sequential(nn.Linear(1, 1, bias=False), nn.Dropout(p=1.0))
with torch.no_grad():
    model[0].weight.fill_(2.0)
x = torch.tensor([[1.0]])

model.eval()
with_grad = model(x)
with torch.no_grad():
    without_grad = model(x)

print("grad enabled ", with_grad.item(), with_grad.requires_grad)
print("grad disabled", without_grad.item(), without_grad.requires_grad)
