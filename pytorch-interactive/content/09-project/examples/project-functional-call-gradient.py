import torch
from torch import nn

model = nn.Linear(1, 1)
with torch.no_grad():
    model.weight.fill_(2.)
    model.bias.fill_(1.)

raw = torch.tensor(2., requires_grad=True)
x = torch.tensor([[3.]])
# 让临时权重保留从 raw 到平方结果的求导路径。
trial_weight = raw.square().reshape(1, 1)
trial = torch.func.functional_call(model, {"weight": trial_weight}, (x,))
loss = trial.sum() + raw
loss.backward()
print("试跑和普通前向", trial.item(), model(x).item())
print("raw 的梯度", raw.grad.item())
