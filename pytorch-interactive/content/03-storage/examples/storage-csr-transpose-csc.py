import warnings
import torch

with warnings.catch_warnings(record=True) as recorded:
    warnings.simplefilter("always")
    matrix = torch.sparse_csr_tensor([0, 2, 3], [0, 2, 1], [10., 20., 30.],
                                     size=(2, 3), check_invariants=True)
    transposed = matrix.transpose(0, 1)

detach_values = False
values = transposed.values().clone() if detach_values else transposed.values()
indices = transposed.row_indices()
begin, end = transposed.ccol_indices()[:2].tolist()
target = begin + (indices[begin:end] == 2).nonzero()[0, 0].item()
values[target] = 99.
print("布局、形状", transposed.layout, tuple(transposed.shape))
print("压缩列指针、行号", transposed.ccol_indices().tolist(), indices.tolist())
print("原表的值", matrix.values().tolist())
print("转置位置", transposed.to_dense()[2, 0].item())
