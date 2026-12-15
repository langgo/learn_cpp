import torch

table = torch.arange(6).reshape(2, 3).T
print("原表", table.tolist(), "步长", table.stride())
keep_order = True
flat = table.reshape(-1) if keep_order else table.resize_(6)
print("输出", flat.tolist())
print("表现在的形状", tuple(table.shape))
