import torch

x = torch.tensor([0., 2.], requires_grad=True)
valid = x != 0
denominator = torch.where(valid, x, 1.)
result = torch.where(valid, 1 / denominator, 0.)
result.sum().backward()
print(result.tolist())
print(x.grad.tolist())
