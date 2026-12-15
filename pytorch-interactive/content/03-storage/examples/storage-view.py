import torch

table = torch.tensor([[2, 4, 6], [3, 5, 7]])
row = table[1]
row[0] = 99
print(table.tolist())
print(row.tolist())
