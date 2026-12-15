import torch
from torch import nn

model = nn.Module()
model.scale = nn.Parameter(torch.tensor(2.0))
model.offset = torch.tensor(1.0, requires_grad=True)
model.projection = nn.Linear(2, 1, bias=False)

print([name for name, _ in model.named_parameters()])
print([name for name, _ in model.named_children()])
