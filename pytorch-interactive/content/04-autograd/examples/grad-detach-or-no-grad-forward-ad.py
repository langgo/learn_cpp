import torch
from torch.autograd import forward_ad

detach_square = False

def score(gain):
    if detach_square:
        square = gain.square().detach()
    else:
        with torch.no_grad():
            square = gain.square()
    return 2 * gain + square


gain = torch.tensor(3., requires_grad=True)
value = score(gain)
value.backward()
print("分数和反向梯度", value.item(), gain.grad.item())
with forward_ad.dual_level():
    carried = forward_ad.make_dual(gain, torch.ones_like(gain))
    _, tangent = forward_ad.unpack_dual(score(carried))
    print("前向方向导数", tangent.item())
