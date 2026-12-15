import torch

table = torch.tensor([[1, 2], [3, 4]])
repeats = (2,)
print("一维变成三行", torch.tile(torch.tensor([1, 2]), (3, 1)).tolist())
print("二维表的重复", torch.tile(table, repeats).tolist())
