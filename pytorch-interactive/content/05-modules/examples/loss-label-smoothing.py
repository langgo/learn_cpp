import torch
from torch import nn

epsilon = 0.3
idx = torch.tensor([0])
hard = torch.tensor([[1.0, 0.0, 0.0]], dtype=torch.float64)
soft = (1 - epsilon) * hard + epsilon / 3

def check(target, smoothing):
    logits = torch.zeros(1, 3, dtype=torch.float64, requires_grad=True)
    loss = nn.CrossEntropyLoss(label_smoothing=smoothing)(logits, target)
    loss.backward()
    return round(loss.item(), 6), [round(v, 6) for v in logits.grad[0].tolist()]

print("概率目标", [round(v, 6) for v in soft[0].tolist()])
print("内置", check(idx, epsilon))
print("手工", check(soft, 0))
print("无平滑", check(idx, 0))
