import torch
from torch import nn

a = torch.tensor(.25, dtype=torch.float64, requires_grad=True)
equal_scores = False
scores = torch.tensor([2., 2. if equal_scores else -2.], dtype=torch.float64)
target = torch.stack((a, 1 - a))
builtin = nn.CrossEntropyLoss()(scores, target)
explicit = -(target * scores.log_softmax(dim=0)).sum()
actual, = torch.autograd.grad(builtin, a)
expected, = torch.autograd.grad(explicit, a)
print("目标", target.tolist())
torch.testing.assert_close(actual, expected)
print("混合系数梯度", actual.item())
