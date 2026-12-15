import torch

readings = torch.tensor([[11, 12], [21, 22]])
keep = torch.tensor([True, False])
mask = keep
print("掩码选值", torch.masked_select(readings, mask).tolist())
print("保留记录轴", readings[keep].tolist())
print("保留特征列", readings[:, keep].tolist())
