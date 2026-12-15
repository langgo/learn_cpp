import torch
from torch import nn

weight = nn.Parameter(torch.tensor(0.0))
optimizer = torch.optim.SGD([weight], lr=0.25)

optimizer.zero_grad(set_to_none=True)
loss = (weight - 2).square()
loss.backward()
optimizer.step()
print(f"weight {weight.item():.1f}")
print(f"remaining grad {weight.grad.item():.1f}")
