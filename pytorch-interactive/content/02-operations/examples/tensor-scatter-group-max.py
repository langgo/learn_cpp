import torch

groups = torch.tensor([0, 2, 0, 2])
measurements = torch.tensor([-7.0, -8.0, -3.0, -5.0])
empty_default = torch.zeros(5)
largest = empty_default.scatter_reduce(0, groups, measurements, "amax", include_self=False)
print(largest.tolist())
