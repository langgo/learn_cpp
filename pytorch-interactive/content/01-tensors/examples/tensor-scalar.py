import torch

count = torch.tensor(7)
print(tuple(count.shape), count.numel())
print(type(count.item()).__name__)
