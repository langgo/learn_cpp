import torch

reads = torch.tensor([[3, 4, 3], [1, 4, 2]])
allowed = torch.tensor([[1, 3], [2, 4]])
per_row = True
if per_row:
    comparisons = reads[:, :, None] == allowed[:, None, :]
    passes = comparisons.any(dim=-1)
else:
    passes = torch.isin(reads, allowed)
print("通过位置", passes.tolist())
print("每行通过数", passes.sum(dim=1).tolist())
