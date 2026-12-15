import torch

prediction = torch.tensor([4., 10.])
target = torch.tensor([3., 13.])
delta = prediction - target
error = delta.abs()
print(error.tolist())
print(error.mean().item())
