import torch
from torch import nn

model = nn.Linear(1, 1, bias=False)
with torch.no_grad():
    model.weight.zero_()
x = torch.tensor([[1.0]])
y = torch.tensor([[2.0]])
optimizer = torch.optim.SGD(model.parameters(), lr=0.25)

loss = nn.functional.mse_loss(model(x), y)
loss.backward()
print(f"loss {loss.item():.1f}")
print(f"grad {model.weight.grad.item():.1f}")
print(f"before {model.weight.item():.1f}")

optimizer.step()
print(f"after {model.weight.item():.1f}")
