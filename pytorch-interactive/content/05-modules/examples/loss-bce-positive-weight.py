import torch
from torch import nn

targets = torch.tensor([1.0, 0.0, 0.0, 0.0])

def gradient(weight):
    scores = torch.zeros(4, requires_grad=True)
    loss = nn.BCEWithLogitsLoss(pos_weight=torch.tensor(weight))(scores, targets)
    part, = torch.autograd.grad(loss, scores)
    print(part[0].item(), part[1:].sum().item(), part.sum().item())

gradient(1.0)
gradient(3.0)
