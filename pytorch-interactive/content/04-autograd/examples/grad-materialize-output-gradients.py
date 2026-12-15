import torch

materialize = False

class Scores(torch.autograd.Function):
    @staticmethod
    def forward(ctx, values):
        ctx.set_materialize_grads(materialize)
        return 2 * values, 3 * values

    @staticmethod
    def backward(ctx, primary, auxiliary):
        print("辅助路径梯度", None if auxiliary is None else auxiliary.tolist())
        return 2 * primary if auxiliary is None else 2 * primary + 3 * auxiliary

for factor in (None, 0, 1):
    x = torch.tensor([1., 3.], requires_grad=True)
    main, aux = Scores.apply(x)
    loss = main.sum() if factor is None else main.sum() + factor * aux.sum()
    loss.backward()
    print("权重和输入梯度", factor, x.grad.tolist())
