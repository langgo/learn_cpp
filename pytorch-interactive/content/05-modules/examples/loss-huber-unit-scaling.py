import torch
from torch import nn

def trial(unit, compensate):
    weight = torch.tensor(1., requires_grad=True)
    x = torch.tensor([1., 2.])
    target = torch.tensor([0., -1.])
    huber = nn.HuberLoss(delta=2. * unit)
    converted = huber(weight * x * unit, target * unit)
    loss = converted / unit**2 if compensate else converted
    loss.backward()
    with torch.no_grad():
        updated = weight - .125 * weight.grad
    print("换算倍数", unit, "损失、梯度和新值",
          [round(v.item(), 6) for v in (loss, weight.grad, updated)])

trial(1., True)
compensate = True
trial(100., compensate)
