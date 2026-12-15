import torch

active = torch.tensor(2., requires_grad=True)
zero = torch.tensor(3., requires_grad=True)
unused = torch.tensor(4., requires_grad=True)
loss = active.square() + 0 * zero
grads = torch.autograd.grad(loss, (active, zero, unused), allow_unused=True)
print([None if g is None else g.item() for g in grads])
print(active.grad, zero.grad, unused.grad)
