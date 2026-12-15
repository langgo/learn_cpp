import torch
from torch import nn

votes = torch.tensor([[2., 1.], [0., 1.]])
scores = torch.zeros_like(votes, requires_grad=True)
labels = votes / votes.sum(1, keepdim=True)
per_sample = nn.CrossEntropyLoss(reduction="none")(scores, labels)
per_sample.mean().backward()
print("单条损失", [round(v, 6) for v in per_sample.tolist()])
print("梯度", [[round(v, 6) for v in row] for row in scores.grad.tolist()])
