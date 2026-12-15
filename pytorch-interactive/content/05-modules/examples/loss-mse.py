import torch
from torch import nn

predictions = torch.tensor([[2.0], [4.0]])
targets = torch.tensor([[1.0], [2.0]])
loss_fn = nn.MSELoss(reduction="mean")
loss = loss_fn(predictions, targets)

print(tuple(loss.shape))
print(loss.tolist())
