import torch
from torch.utils.data import DataLoader, WeightedRandomSampler

records = [10, 20, 30, 40]
weights = torch.tensor([1., 0., 2., 0.])
filter_zero = True
active = weights > 0 if filter_zero else torch.ones_like(weights, dtype=torch.bool)
rows = [row for row, allowed in zip(records, active.tolist()) if allowed]
selected = weights[active]
if rows:
    sampler = WeightedRandomSampler(selected, min(4, len(rows)), replacement=False)
    result = sorted(DataLoader(rows, sampler=sampler, batch_size=None))
else:
    result = []

print("候选货号", rows)
print("实际读取", result)
