import torch

table = torch.tensor([[10, 11], [20, 21], [30, 31]])
use_scalar = True

# 零维整型索引选一行。一维索引则先产生高级索引的副本。
index = torch.tensor(1) if use_scalar else torch.tensor([1])
selected = table[index]
row = selected.squeeze(0)
row.add_(5)
print("索引类型和形状", index.dtype, tuple(index.shape))
print("压轴前后", tuple(selected.shape), tuple(row.shape))
print("修改读出的行后", table[1].tolist())

# 高级索引作为赋值目标时，写入仍发生在 table。
table[torch.tensor([1])] = torch.tensor([[90, 91]])
print("作为赋值目标后", table.tolist())
