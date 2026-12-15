import torch
from torch import nn

model = nn.Linear(1, 1, bias=False)
with torch.no_grad():
    model.weight.fill_(2.)

keep_vars = False
entry = model.state_dict(keep_vars=keep_vars)["weight"]
prediction = model(torch.ones(1, 1))
loss = prediction.square().sum() + entry.square().sum()
loss.backward()
print("状态仍需梯度", entry.requires_grad)
print("总损失", loss.item(), "权重梯度", model.weight.grad.item())
