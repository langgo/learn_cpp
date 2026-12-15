import torch
from torch import nn

logits = torch.zeros(2, 2, dtype=torch.float64)
index = torch.tensor([0, 1])
probability = torch.eye(2, dtype=torch.float64)
weight = torch.tensor([1.0, 3.0], dtype=torch.float64)

per_sample = nn.CrossEntropyLoss(weight=weight, reduction="none")
average = nn.CrossEntropyLoss(weight=weight)
values = per_sample(logits, index)
other = per_sample(logits, probability)
torch.testing.assert_close(values, other)
print("每项", [round(value, 6) for value in values.tolist()])
print("默认平均", round(average(logits, index).item(), 6),
      round(average(logits, probability).item(), 6))
print("按原分母", round((other.sum() / weight[index].sum()).item(), 6))
