import torch

def gradient_change(loss, x, direction):
    gradient, = torch.autograd.grad(loss, x, create_graph=True)
    product = gradient @ direction.detach()
    if not product.requires_grad:
        return torch.zeros_like(x)
    change, = torch.autograd.grad(product, x, allow_unused=True)
    return torch.zeros_like(x) if change is None else change

x = torch.tensor([2.0, -1.0], requires_grad=True)
direction = torch.tensor([3.0, 4.0])
loss = x[0].square() * x[1] + x[1] ** 3
print(gradient_change(loss, x, direction).tolist())
print(gradient_change((2 * x).sum(), x, direction).tolist())
print(x.grad)
