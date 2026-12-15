import torch

raw = torch.tensor([1, 2], device="cpu")
converted = raw.to(device="cpu", dtype=torch.float32)
print(raw.device.type, raw.dtype)
print(converted.device.type, converted.dtype)
print(raw is converted)
