import torch
from torch import nn

logits = torch.tensor([[2.0], [-2.0]])
targets = torch.tensor([[1.0], [0.0]])
loss_fn = nn.BCEWithLogitsLoss()
loss = loss_fn(logits, targets)

print(tuple(logits.shape), targets.dtype)
print(round(loss.item(), 4))
