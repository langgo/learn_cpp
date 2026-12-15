import torch
from torch import nn


def data_bytes(tensor):
    return tensor.numel() * tensor.element_size()


lookup = nn.Embedding(4, 1, sparse=True)
ids = torch.tensor([2, 2, 2])
lookup(ids).sum().backward()
raw = lookup.weight.grad
merge = False
if merge:
    measured = raw.coalesce()
    indices, values = measured.indices(), measured.values()
else:
    indices, values = raw._indices(), raw._values()

print("权重和稠密梯度的字节数", data_bytes(lookup.weight))
print("稀疏索引和值", indices.tolist(), values.tolist())
print("稀疏梯度数据字节", data_bytes(indices) + data_bytes(values))
