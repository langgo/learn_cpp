import torch

readings = torch.tensor([10, 30, 50], dtype=torch.int64)
selected = torch.full_like(readings, True, dtype=torch.bool)
selected[1] = False
print("索引类型", selected.dtype)
print("索引内容", selected.tolist())
print("筛选结果", readings[selected].tolist())
