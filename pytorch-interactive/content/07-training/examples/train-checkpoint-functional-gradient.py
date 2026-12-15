import torch
from torch.utils.checkpoint import checkpoint

x = torch.tensor(2., requires_grad=True)
w = torch.tensor(3., requires_grad=True)
w.grad = torch.tensor(-7.)
reentrant = False
prediction = checkpoint(lambda sample: w * sample.square(), x, use_reentrant=reentrant)
g, = torch.autograd.grad(prediction, x)
print("前向结果、输入梯度", prediction.item(), g.item())
print("原梯度槽", x.grad, w.grad.item())
