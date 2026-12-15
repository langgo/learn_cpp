import torch
from torch import nn


def validate(model, x):
    was_training = model.training
    model.eval()
    try:
        with torch.no_grad():
            return model(x).square().mean().item()
    finally:
        model.train(was_training)


model = nn.Sequential(nn.Linear(1, 1, bias=False), nn.Dropout(p=1.0))
with torch.no_grad():
    model[0].weight.fill_(2.)
model.train()
try:
    print("验证", validate(model, torch.tensor([[1.], [3.]])))
except RuntimeError:
    print("输入不符合线性层的形状")
print("退出时仍在训练模式", model.training)
