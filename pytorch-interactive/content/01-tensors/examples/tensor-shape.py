import torch

readings = torch.tensor([[2, 4, 6], [3, 5, 7]])
print(tuple(readings.shape))
print(readings.ndim, readings.numel())
