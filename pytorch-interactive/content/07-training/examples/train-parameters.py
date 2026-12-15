import torch
from torch import nn

first = nn.Linear(1, 1, bias=False)
second = nn.Linear(1, 1, bias=False)
with torch.no_grad():
    first.weight.fill_(2.0)
    second.weight.fill_(3.0)

first.weight.requires_grad_(False)
optimizer = torch.optim.SGD(second.parameters(), lr=0.125)
x = torch.tensor([[1.0]], requires_grad=True)

optimizer.zero_grad(set_to_none=True)
loss = second(first(x)).square().mean()
loss.backward()
print("input grad", x.grad.item())
print("first grad", first.weight.grad)
print("second grad", second.weight.grad.item())

optimizer.step()
print("weights", first.weight.item(), second.weight.item())
