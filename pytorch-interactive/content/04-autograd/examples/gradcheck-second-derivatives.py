import torch

class Cube(torch.autograd.Function):
    @staticmethod
    def forward(ctx, x, save_factor):
        ctx.save_factor = save_factor
        ctx.save_for_backward(3 * x.square() if save_factor else x)
        return x.pow(3)

    @staticmethod
    def backward(ctx, seed):
        (saved,) = ctx.saved_tensors
        factor = saved if ctx.save_factor else 3 * saved.square()
        return seed * factor, None

x = torch.tensor([0.5, 1.5], dtype=torch.float64, requires_grad=True)
save_factor = False
def cube(value):
    return Cube.apply(value, save_factor)

print("一阶检查", torch.autograd.gradcheck(cube, (x,)))
print("二阶检查", torch.autograd.gradgradcheck(cube, (x,), raise_exception=False))
