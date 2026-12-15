import torch
values = torch.tensor([[3.0, float("nan"), -1.0], [float("nan")] * 3])
valid = ~torch.isnan(values)
safe = torch.where(valid, values, 0.0)
print(safe.sum(dim=1).tolist())
print(valid.sum(dim=1).tolist())
