import torch

x = torch.tensor(3., requires_grad=True)
square = x * x
linear = 2 * x
total = square + linear
total.backward()
print(x.grad.item())
