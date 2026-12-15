import torch
from torch import nn

logits = torch.tensor([-2., 2.])
labels = torch.tensor([0., 1.])
probability = logits.sigmoid()
criterion = nn.BCEWithLogitsLoss(reduction="none")
loss = criterion(logits, labels)

print((logits >= 0).tolist(), (probability >= 0.5).tolist())
print([round(value, 4) for value in loss.tolist()])
