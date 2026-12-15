import torch

readings = torch.tensor([40000.0, 40000.0], dtype=torch.float16)
partial = readings.sum()
later = partial.to(torch.float32)
wide = readings.sum(dtype=torch.float32)
print("默认结果", partial.dtype, partial.item())
print("归约后转换", later.dtype, later.item())
print("归约时指定", wide.dtype, wide.item())
print("源类型", readings.dtype)
