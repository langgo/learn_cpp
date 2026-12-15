import torch

features = torch.zeros((3, 4), dtype=torch.float64)
work = features.new_full((features.shape[0], 2), 0.25)
print(tuple(work.shape))
print(work.dtype, work.device.type)
print(work.tolist())
