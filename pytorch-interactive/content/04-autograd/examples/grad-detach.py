import torch

x = torch.tensor(3., requires_grad=True)
tracked = x * x
fixed = (2 * x).detach()
loss = tracked + fixed
loss.backward()
print(loss.item(), fixed.requires_grad)
print(x.grad.item())
