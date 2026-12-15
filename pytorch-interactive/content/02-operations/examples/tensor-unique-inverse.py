import torch

features = torch.tensor([[2, 1], [1, 2], [2, 1], [3, 3]])
distinct, inverse = torch.unique(features, dim=0, return_inverse=True)
print("不同的行", distinct.tolist())
print("逆索引", inverse.tolist())
print("取回原输入", distinct[inverse].tolist())
