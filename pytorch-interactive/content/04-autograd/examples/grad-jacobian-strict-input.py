import torch

x = torch.tensor(0.)
y = torch.tensor(2.)


def score(x, y):
    return x.square()


print("普通雅可比", tuple(item.item() for item in torch.autograd.functional.jacobian(score, (x, y))))
include_y = False
if include_y:
    torch.autograd.functional.jacobian(score, (x, y), strict=True)
else:
    print("只检查已接入项", torch.autograd.functional.jacobian(torch.square, x, strict=True).item())
