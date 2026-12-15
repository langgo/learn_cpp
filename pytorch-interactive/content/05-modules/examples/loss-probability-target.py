import torch
from torch import nn
logits = torch.tensor([[0.0, 2.0]])
alpha = 0.25
criterion = nn.CrossEntropyLoss(reduction="none")
target = torch.tensor([[1 - alpha, alpha]])
direct = criterion(logits, target)
part = (1 - alpha) * criterion(logits, torch.tensor([0])) + alpha * criterion(logits, torch.tensor([1]))
torch.testing.assert_close(direct, part)
print(target.tolist())
print(round(direct.item(), 6))
