import torch

base = torch.arange(20).reshape(5, 4)
window = base[2:, 1:]
row, col = 1, 1
relative = row * window.stride(0) + col * window.stride(1)
use_absolute = True
offset = window.storage_offset() + relative if use_absolute else relative
picked = window.as_strided((2,), (window.stride(0),), offset)
print("读出", picked.tolist(), "步长与偏移", picked.stride(), picked.storage_offset())
picked[1] = -1
print("下标 2 的行", base[2].tolist())
print("下标 4 的行", base[4].tolist())
