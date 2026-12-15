import math
import torch
from torch import nn
weight = torch.tensor([1.0, 3.0])
batches = [
    (torch.zeros(3, 2), torch.tensor([0, 1, -100])),
    (torch.tensor([[0.0, math.log(3)]]), torch.tensor([1])),
    (torch.zeros(1, 2), torch.tensor([-100])),
]
loss_sum = nn.CrossEntropyLoss(weight=weight, ignore_index=-100, reduction="sum")
total, normalizer = 0.0, 0.0
for logits, target in batches:
    total += loss_sum(logits, target).item()
    normalizer += weight[target[target != -100]].sum().item()
if normalizer == 0:
    raise ValueError("no positive effective weight")
print(normalizer)
print(round(total / normalizer, 6))
