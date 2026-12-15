import warnings

import torch

table = torch.tensor([10, 20, 30, 40])
borrow = False
out = table[1:1] if borrow else torch.empty(0, dtype=table.dtype)
shares = out.untyped_storage().data_ptr() == table.untyped_storage().data_ptr()
print("数量、偏移、共享", out.numel(), out.storage_offset(), shares)
with warnings.catch_warnings(record=True) as recorded:
    torch.add(torch.tensor([6, 7]), 1, out=out)
print("结果、警告数", out.tolist(), len(recorded))
print("原表", table.tolist())
