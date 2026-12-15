import torch

z = torch.tensor(1. + 2.j, dtype=torch.complex128, requires_grad=True)
y = z.square()
use_seed = True
if use_seed:
    grad, = torch.autograd.grad(y, z, grad_outputs=y.new_tensor(3. - 2.j))
else:
    grad, = torch.autograd.grad(y, z)

reference, = torch.autograd.grad(3 * z.square().real - 2 * z.square().imag, z)
print("种子反传与实目标反传", grad.item(), reference.item())
