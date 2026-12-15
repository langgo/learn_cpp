import warnings

import torch


class Square(torch.autograd.Function):
    @staticmethod
    def forward(ctx, x):
        ctx.save_for_backward(x)
        ctx.save_for_forward(x)
        return x.square()

    @staticmethod
    def backward(ctx, upstream):
        (x,) = ctx.saved_tensors
        return 2 * x * upstream

    @staticmethod
    def jvp(ctx, direction):
        (x,) = ctx.saved_tensors
        # 模拟与正确 backward 相独立的一处系数错误。
        return (2 * x + 1) * direction


x = torch.tensor([.25, 2.], dtype=torch.float64, requires_grad=True)
print("前向值", Square.apply(x).tolist())
with warnings.catch_warnings():
    # Python 3.15 下仅屏蔽该导入路径已知的 TorchScript 警告。
    warnings.filterwarnings("ignore", message=r"`torch\.jit\.script` is not supported in Python 3\.14\+.*",
                            category=FutureWarning)
    print("默认检查", torch.autograd.gradcheck(Square.apply, (x,), raise_exception=False))
    print("同时检查 JVP", torch.autograd.gradcheck(
        Square.apply, (x,), check_forward_ad=True, raise_exception=False
    ))
