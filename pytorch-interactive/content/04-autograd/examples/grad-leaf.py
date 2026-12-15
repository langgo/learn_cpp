import torch

x = torch.tensor(3., requires_grad=True)
middle = x * 2
middle.retain_grad()
loss = middle * middle
loss.backward()
print(x.is_leaf, middle.is_leaf)
print(x.grad.item(), middle.grad.item())
