import torch

raw = torch.tensor([-32768, -32767, 0, 32767], dtype=torch.int16)
expand_first = True
magnitude = raw.int().abs() if expand_first else raw.abs().int()
print("幅值", magnitude.tolist(), magnitude.dtype)
print("幅值至少 32768 的位置", (magnitude >= 32768).nonzero().flatten().tolist())
print("原读数", raw.tolist())
