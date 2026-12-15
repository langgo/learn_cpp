import torch

raw = torch.tensor([2, 4, 6])
scale = torch.tensor([1, 2, 3])
shifted = raw + 10
calibrated = shifted * scale
print(calibrated.tolist())
print(raw.tolist())
