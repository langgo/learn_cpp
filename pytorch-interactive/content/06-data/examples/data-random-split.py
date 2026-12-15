import torch
from torch.utils.data import random_split

dataset = torch.tensor([18, 20, 21, 19, 22])
generator = torch.Generator().manual_seed(25)
train, valid = random_split(dataset, [3, 2], generator=generator)
train_indices = set(train.indices)
valid_indices = set(valid.indices)

print("sizes:", len(train), len(valid))
print("disjoint:", train_indices.isdisjoint(valid_indices))
print("covers original indices:", (train_indices | valid_indices) == set(range(len(dataset))))
