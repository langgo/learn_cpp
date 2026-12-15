import torch

x = torch.tensor(3., requires_grad=True)
loss = x * x
(gradient,) = torch.autograd.grad(loss, x)
print(gradient.item())
print(x.grad)
