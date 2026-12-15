import torch

source = torch.tensor([2.0], dtype=torch.float64)
parameter = source.to(torch.float32).requires_grad_()
print(parameter.is_leaf)
optimizer = torch.optim.SGD([parameter], lr=0.25)
parameter.square().sum().backward()
print(parameter.grad.tolist())
optimizer.step()
print(parameter.tolist())
