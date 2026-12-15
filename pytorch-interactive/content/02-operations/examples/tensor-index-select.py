import torch

table = torch.tensor([[10., 20., 30.], [40., 50., 60.]])
columns = torch.tensor([2, 0], dtype=torch.int64)
selected = table.index_select(1, columns)
print(tuple(selected.shape))
print(selected.tolist())
