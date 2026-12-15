import torch
from torch.utils.data import random_split

records = list(range(7))
fractions = [0.5, 0.3, 0.2]
first = random_split(records, fractions, generator=torch.Generator().manual_seed(7))
again = random_split(records, fractions, generator=torch.Generator().manual_seed(7))
print([len(part) for part in first])
print([part.indices for part in first] == [part.indices for part in again])
