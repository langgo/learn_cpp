import torch
from torch.nn import functional as F

logits = torch.tensor([[0., 0.]], requires_grad=True)
target = torch.tensor([[.25, .75]])
valid_entries = ((0 <= target) & (target <= 1)).all(dim=-1)
normalized_rows = torch.isclose(target.sum(dim=-1), torch.ones(1))
print("合法概率", bool((valid_entries & normalized_rows).all()))

loss = F.cross_entropy(logits, target)
loss.backward()
print("损失", round(loss.item(), 6))
print("梯度", logits.grad.tolist())
