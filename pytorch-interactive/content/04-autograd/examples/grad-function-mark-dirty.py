import torch


class ExternalAdd(torch.autograd.Function):
    @staticmethod
    def forward(ctx, work, declare):
        # 用 NumPy 共享视图模拟扩展直接写存储。
        work.detach().numpy()[...] += 1
        if declare:
            ctx.mark_dirty(work)
        return work

    @staticmethod
    def backward(ctx, grad):
        return grad, None


source = torch.tensor([2.0], requires_grad=True)
work = source * 1
old_loss = work.square().sum()
declare = True
ExternalAdd.apply(work, declare)
print("前向和当前读数", old_loss.item(), work.item())
try:
    old_loss.backward()
except RuntimeError as error:
    if "modified by an inplace operation" not in str(error):
        raise
    print("旧前向的版本检查发现改写")
else:
    print("读到的梯度", source.grad.item())
