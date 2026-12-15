import torch

row = torch.tensor([[2, 3, 4]])
table = row.expand(3, -1)
print(table.stride())
print(table.tolist())
