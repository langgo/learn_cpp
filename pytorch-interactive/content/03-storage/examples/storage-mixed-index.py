import torch
table = torch.arange(1, 10).reshape(3, 3)
view = table[1:, 1:]
selected = table[[1, 2], 1:]
view[:, 0] = -1
selected[:, 1] = -2
table[[0, 2]][:, 0] = -9
print(table.tolist())
print(selected.tolist())
