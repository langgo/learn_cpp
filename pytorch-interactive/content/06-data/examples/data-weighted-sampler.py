import torch
from torch.utils.data import WeightedRandomSampler

labels = torch.tensor([0, 0, 0, 2])
counts = torch.bincount(labels)
weights = counts[labels].to(torch.float64).reciprocal()
sampler = WeightedRandomSampler(weights, 5, replacement=True)
draws = list(sampler)
print([round(value, 3) for value in weights.tolist()])
print([weights[labels == category].sum().item() for category in (0, 2)])
print(len(draws), all(0 <= index < len(labels) for index in draws))
