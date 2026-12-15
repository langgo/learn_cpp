import torch

base = torch.tensor([[1, 2, 3, 4], [5, 6, 7, 8]])
proposal = torch.tensor([[10, 20, 30, 40], [50, 60, 70, 80]])
use_coordinates = True
keep = torch.tensor([[False, True, False, True], [True, False, False, False]])
# 每项取同一位置的候选值。
result = torch.where(keep, proposal, base) if use_coordinates else base.masked_scatter(keep, proposal)
print(result.tolist())
