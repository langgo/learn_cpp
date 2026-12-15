import torch
from torch import nn

logits = torch.tensor([[2.0, 0.0, 0.0], [0.0, 0.0, 2.0]])
targets = torch.tensor([0, 1], dtype=torch.long)
loss_fn = nn.CrossEntropyLoss(reduction="mean")
loss = loss_fn(logits, targets)

print(tuple(logits.shape), tuple(targets.shape))
print(tuple(loss.shape))
print(loss)
