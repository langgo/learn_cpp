import torch

table = torch.tensor([[10., 100.], [20., 200.], [30., 300.]])
print("有候选时", table[torch.tensor([2, 0])].tolist())
ids = []
indices = torch.tensor(ids, dtype=torch.int64, device=table.device)
print("索引类型", indices.dtype)
matches = table[indices]
print("结果", tuple(matches.shape), matches.tolist())
