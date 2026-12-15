import torch

readings = torch.tensor([[1, 2, 3], [4, 5, 6]])
day_offset = torch.tensor([10, 20])
column = day_offset.unsqueeze(1)
print(tuple(column.shape))
print((readings + column).tolist())
