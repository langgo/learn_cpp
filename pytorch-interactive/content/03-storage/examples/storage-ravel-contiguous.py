import torch

original = torch.arange(12).reshape(2, 6)
window = original[:, ::2]
use_ravel = True
result = torch.ravel(window) if use_ravel else torch.flatten(window)
shares_start = result.data_ptr() == window.data_ptr()
print("向量、步长、同起点", result.tolist(), result.stride(), shares_start)
result[0] = 99
print("写入后的原表首格", original[0, 0].item())
