import torch

class ListScale(torch.autograd.Function):
    @staticmethod
    def forward(ctx, x, params):
        w = params[0]
        ctx.save_for_backward(x, w)
        return x * w

    @staticmethod
    def backward(ctx, g):
        _, w = ctx.saved_tensors
        return g * w, None

class TensorScale(torch.autograd.Function):
    @staticmethod
    def forward(ctx, x, w):
        ctx.save_for_backward(x, w)
        return x * w

    @staticmethod
    def backward(ctx, g):
        x, w = ctx.saved_tensors
        return g * w, g * x

use_list = False
scales = (lambda x, w: ListScale.apply(x, [w]),) if use_list else (TensorScale.apply,)
for scale in scales:
    x = torch.tensor(2.0, requires_grad=True)
    w = torch.tensor(3.0, requires_grad=True)
    scale(x, w).backward()
    print(x.grad.item(), None if w.grad is None else w.grad.item())
