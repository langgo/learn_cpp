import torch
from torch import nn

variance = torch.tensor([0.25, 2.], dtype=torch.float64, requires_grad=True)
external = False
argument = variance.clamp_min(1.) if external else variance
losses = nn.GaussianNLLLoss(eps=1., reduction="none")(
    variance.new_tensor([2., 3.]), variance.new_tensor([0., 1.]), argument)
losses.sum().backward()
print("两条损失", [round(v, 6) for v in losses.tolist()])
print("原始方差梯度", variance.grad.tolist())
