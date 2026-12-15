import torch
from torch import nn
saved = {"weight": torch.tensor([[1 + 2 ** -30]], dtype=torch.float64)}
model = nn.Linear(1, 1, bias=False, dtype=torch.float32)
model.load_state_dict(saved)
print(saved["weight"].dtype, model.weight.dtype)
model.double()
x = torch.ones(1, 1, dtype=torch.float64)
print(model(x).item())
model.load_state_dict(saved)
print(model(x).item())
