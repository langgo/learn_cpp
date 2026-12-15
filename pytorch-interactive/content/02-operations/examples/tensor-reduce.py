import torch

readings = torch.tensor([[1, 2, 3], [4, 5, 6]])
daily = readings.sum(dim=1)
print(daily.tolist(), tuple(daily.shape))
print(readings.sum().item())
