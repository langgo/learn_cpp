import torch

x = torch.tensor(3., requires_grad=True)
y = x * x
y.backward()
print(y.item(), x.grad.item())
