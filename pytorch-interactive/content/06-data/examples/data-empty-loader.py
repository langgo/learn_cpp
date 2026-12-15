import torch
from torch.utils.data import DataLoader, TensorDataset

dataset = TensorDataset(torch.empty(0, 2))
print("样本数", len(dataset))
loader = DataLoader(dataset, batch_size=2, shuffle=False)
consumed = sum(len(rows) for rows, in loader)
metric = None if consumed == 0 else consumed
print("批次数", len(loader))
print("验证数据计数", metric)
