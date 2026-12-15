import torch

readings = torch.zeros((2, 3), dtype=torch.int64)
print(readings.tolist())
print(torch.arange(2, 7, 2).tolist())
