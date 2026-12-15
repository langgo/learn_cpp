import torch

def score(x):
    return x.square().sum()

x = torch.tensor([1., 4.], requires_grad=True)
direction = torch.tensor([2., -1.])
disable_reverse = True
with torch.set_grad_enabled(not disable_reverse):
    plain = score(x)
    value, tangent = torch.func.jvp(score, (x,), (direction,))
    print("普通评分可反传", plain.requires_grad)
    print("值与方向导数", value.item(), tangent.item())

reverse, = torch.autograd.grad(score(x), x)
print("块外反向点积", (reverse * direction).sum().item())
