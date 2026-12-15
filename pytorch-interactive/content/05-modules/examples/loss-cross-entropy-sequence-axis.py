import torch
from torch import nn

logits = torch.tensor([[[4.0, 0.0], [4.0, 0.0]]])
target = torch.tensor([[0, 0]])
criterion = nn.CrossEntropyLoss()
print("直接传入", round(criterion(logits, target).item(), 6))

by_class = logits.transpose(1, 2)
print("明确类别轴", round(criterion(by_class, target).item(), 6))
print("展平时间步", round(criterion(logits.reshape(-1, 2), target.reshape(-1)).item(), 6))
