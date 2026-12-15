import torch
from torch import nn

def gradient(criterion):
    predict = torch.tensor([-2.0, -0.5, 0.5, 2.0], requires_grad=True)
    loss = criterion(predict, torch.zeros_like(predict))
    return torch.autograd.grad(loss, predict)[0].tolist()

print(gradient(nn.SmoothL1Loss(beta=1.0, reduction="sum")))
print(gradient(nn.MSELoss(reduction="sum")))
