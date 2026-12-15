import torch

coeff = torch.tensor([[2.], [3.]], dtype=torch.float64, requires_grad=True)
def loss(values):
    return values.square().sum()

expand_inside = True
if expand_inside:
    def model(values):
        return loss(values.expand(-1, 3))

    print("gradcheck", torch.autograd.gradcheck(model, (coeff,)))
    gradient, = torch.autograd.grad(model(coeff), coeff)
    print("原始参数梯度", gradient.tolist())
else:
    shared = coeff.expand(-1, 3)
    print("展开步长", shared.stride())
    torch.autograd.gradcheck(loss, (shared,))
