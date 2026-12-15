import torch
from torch import nn

logits = torch.zeros((3, 2))
labels = torch.tensor([0, -100, 1])
valid = labels != -100
mean = nn.CrossEntropyLoss(ignore_index=-100)(logits, labels)
total = nn.CrossEntropyLoss(ignore_index=-100, reduction="sum")(logits, labels)
print(valid.tolist())
print(f"均值 {mean.item():.6f}，总和 {total.item():.6f}")
