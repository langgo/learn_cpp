import torch

total = torch.tensor([[3, 8, 12], [1, 3, 4]])
deltas = torch.diff(total, dim=1)
print(tuple(deltas.shape))
print(deltas.tolist())
