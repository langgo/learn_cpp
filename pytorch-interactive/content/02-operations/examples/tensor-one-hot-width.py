import torch
from torch.nn import functional as F

batches = [torch.tensor([0, 3]), torch.tensor([1, 1]),
           torch.empty(0, dtype=torch.long)]
counts = []
for labels in batches:
    encoded = F.one_hot(labels, num_classes=4)
    print("编码形状", tuple(encoded.shape))
    counts.append(encoded.sum(dim=0))

table = torch.stack(counts)
print("分批计数", table.tolist())
print("类别总数", table.sum(dim=0).tolist())
