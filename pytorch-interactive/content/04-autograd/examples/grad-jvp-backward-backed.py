import torch


class Square(torch.autograd.Function):
    @staticmethod
    def forward(x):
        return x.square()

    @staticmethod
    def setup_context(ctx, inputs, output):
        ctx.save_for_backward(inputs[0])

    @staticmethod
    def backward(ctx, grad):
        (x,) = ctx.saved_tensors
        return grad * 2 * x


x = torch.tensor(3.)
direction = torch.tensor(2.)
use_forward_ad = False
if use_forward_ad:
    result = torch.func.jvp(Square.apply, (x,), (direction,))
else:
    result = torch.autograd.functional.jvp(Square.apply, x, direction)
print("原值与方向导数", [v.item() for v in result])
