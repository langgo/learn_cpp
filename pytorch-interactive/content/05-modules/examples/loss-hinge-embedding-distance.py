import torch
from torch import nn

distance = torch.tensor([0.25, 0.5, 1.5])
matching = torch.tensor([1., -1., -1.])
swap_labels = False
labels = -matching if swap_labels else matching
per_pair = nn.HingeEmbeddingLoss(margin=1., reduction="none")(distance, labels)
print("逐对损失", per_pair.tolist())
print("平均", round(per_pair.mean().item(), 6))
