import torch

readings = torch.tensor([[2, 4, 6], [3, 5, 7]])
row = readings[1]
section = readings[:, 1:]
print(row.tolist(), tuple(row.shape))
print(section.tolist(), tuple(section.shape))
