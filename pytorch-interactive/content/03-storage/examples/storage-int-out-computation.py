import torch

left = torch.tensor([250, 110], dtype=torch.uint8)
right = torch.tensor([8, 11], dtype=torch.uint8)
output = torch.empty(2, dtype=torch.int64)

# 先扩大操作数，out 继续使用调用者的原缓冲。
widen_add = True
working = left.to(output.dtype) if widen_add else left
torch.add(working, right, out=output)
print("逐项加法", output.tolist(), output.dtype)

torch.sum(torch.stack((left, right)), dim=0, out=output)
print("按两行归约", output.tolist(), output.dtype)
