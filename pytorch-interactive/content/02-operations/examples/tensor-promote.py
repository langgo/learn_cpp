import torch

counts = torch.tensor([1, 2], dtype=torch.int32)
offset = torch.tensor([0.5, 1.5], dtype=torch.float32)
adjusted = counts + offset
print(adjusted.dtype)
print(adjusted.tolist())
