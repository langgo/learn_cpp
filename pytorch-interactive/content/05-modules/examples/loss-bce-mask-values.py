import torch
from torch import nn

raw = torch.tensor([0, 255], dtype=torch.uint8)
decode = True
target = (raw == 255).float() if decode else raw.float()
bias = torch.tensor(2., requires_grad=True)
loss = nn.BCEWithLogitsLoss()(bias.expand_as(target), target)
loss.backward()
print("目标值", target.tolist())
print("损失与梯度", round(loss.item(), 4), round(bias.grad.item(), 4))
