import torch

tables = torch.zeros((2, 3, 4), dtype=torch.int64)
stripe = tables.diagonal(offset=1, dim1=1, dim2=2)
# 视图去掉两根矩阵轴，再把对角线长度放在最后。
print("视图形状", tuple(stripe.shape))

stripe.fill_(7)
print("改动坐标", tables.nonzero().tolist())
print("第一张表", tables[0].tolist())
