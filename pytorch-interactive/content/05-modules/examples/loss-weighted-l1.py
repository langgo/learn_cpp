import torch
from torch import nn

prediction = torch.tensor([2., 4., 8.])
target = torch.tensor([1., 4., 4.])
weight = torch.tensor([1., 2., 3.])

error = nn.L1Loss(reduction="none")(prediction, target)
weighted = (error * weight).sum() / weight.sum()
print(error.tolist())
print(round(weighted.item(), 4))
