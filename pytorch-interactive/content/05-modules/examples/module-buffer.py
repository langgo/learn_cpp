import torch
from torch import nn

model = nn.Module()
model.register_buffer("center", torch.tensor([1.0, 2.0]))
model = model.to(dtype=torch.float64)

print(model.center.dtype)
print(list(model.state_dict()))
print(list(model.parameters()))
