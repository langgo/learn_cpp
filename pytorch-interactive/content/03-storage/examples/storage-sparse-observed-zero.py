import torch

indices = torch.tensor([[0, 0, 1], [0, 1, 2]])
values = torch.tensor([0., 8., 6.])
observed = torch.sparse_coo_tensor(indices, values, (3, 3),
                                  check_invariants=True).coalesce()
use_dense_roundtrip = False
if use_dense_roundtrip:
    observed = observed.to_dense().to_sparse().coalesce()

row = observed.indices()[0]
stored = observed.values()
count = torch.zeros(3).scatter_add_(0, row, torch.ones_like(stored))
total = torch.zeros(3).scatter_add_(0, row, stored)
print("保存的坐标", observed.indices().tolist())
print("各行已上报数", count.tolist())
print("各行均值", (total / count).tolist())
