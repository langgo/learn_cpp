import torch

data = torch.tensor([0, 250, 255], dtype=torch.uint8)
limit = 256
widen = True
comparable = data.to(torch.int16) if widen else data
allowed = comparable < limit

print("掩码", allowed.tolist())
print("保留数据", data[allowed].tolist(), data.dtype)
