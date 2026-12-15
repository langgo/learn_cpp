import torch
from torch.utils.data import DataLoader, SubsetRandomSampler, TensorDataset

dataset = TensorDataset(torch.arange(8))
sampler = SubsetRandomSampler([1, 3, 6], generator=torch.Generator().manual_seed(4))
loader = DataLoader(dataset, batch_size=2, sampler=sampler, drop_last=False)
seen = [ids.numel() for ids, in loader]
print("数据集", len(dataset))
print("采样器", len(sampler))
print("加载器", len(loader))
print("批大小与实际条数", seen, sum(seen))
