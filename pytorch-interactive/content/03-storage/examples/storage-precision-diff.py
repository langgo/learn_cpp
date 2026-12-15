import torch

timestamp = torch.arange(16_777_216, 16_777_219, dtype=torch.int64)
absolute = timestamp.to(torch.float32)
cast_first = absolute.diff()
delta_first = timestamp.diff().to(torch.float32)
print(absolute.tolist())
print(cast_first.tolist(), cast_first.dtype)
print(delta_first.tolist(), delta_first.dtype)
