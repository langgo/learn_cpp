import torch

x = torch.tensor(3., requires_grad=True)
outputs = torch.stack((x * x, 2 * x))
weight = torch.tensor([1., 0.])
outputs.backward(weight)
print(outputs.tolist())
print(x.grad.item())
