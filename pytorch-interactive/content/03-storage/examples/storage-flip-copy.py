import torch

raw = torch.tensor([10, 20, 30, 40])
part = raw[1:3]
reverse = True
selected = part.flip(0) if reverse else part

selected.add_(100)
print("本段", selected.tolist())
print("原数据", raw.tolist())
