import torch
from torch import nn

targets = torch.tensor([0., 1.])
normalize_weight = True
for scale in (1., 2.):
    bias = nn.Parameter(torch.tensor(0.))
    weights = torch.tensor([1., 3.]) * scale
    logits = bias.expand_as(targets)
    if normalize_weight:
        per_sample = nn.BCEWithLogitsLoss(weight=weights, reduction="none")(logits, targets)
        loss = per_sample.sum() / weights.sum()
    else:
        loss = nn.BCEWithLogitsLoss(weight=weights)(logits, targets)
    opt = torch.optim.SGD([bias], lr=1)
    loss.backward()
    opt.step()
    print("倍率、损失、梯度、更新", scale, round(loss.item(), 6),
          bias.grad.item(), bias.item())
