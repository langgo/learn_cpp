import torch
from torch.func import grad, vmap

x = torch.tensor([1., 2.])
y = torch.tensor([1., 5.])
weight = torch.tensor(2., requires_grad=True)


def loss(w, feature, target):
    return .5 * (w * feature - target).square()


def with_autograd(w, feature, target):
    (result,) = torch.autograd.grad(loss(w, feature, target), w)
    return result


compose = True
per_row = grad(loss) if compose else with_autograd
answer = vmap(per_row, in_dims=(None, 0, 0))(weight, x, y)
print("各样本梯度", answer.tolist())
