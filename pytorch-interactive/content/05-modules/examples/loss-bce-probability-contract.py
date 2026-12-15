import torch
from torch import nn

score = -2.0
target = torch.ones(1, dtype=torch.float64)
for name, fused in (("概率入口", False), ("原始分数入口", True)):
    logit = torch.tensor([score], dtype=torch.float64, requires_grad=True)
    if fused:
        loss = nn.BCEWithLogitsLoss()(logit, target)
    else:
        loss = nn.BCELoss()(logit.sigmoid(), target)
    loss.backward()
    value = round(loss.item(), 6)
    slope = round(logit.grad.item(), 6) + 0.0
    print(name, "损失", value, "对 logit 的梯度", slope)
