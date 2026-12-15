import torch
from torch.utils.data import Subset

dataset = torch.tensor([18, 20, 21, 19, 22])
chosen = Subset(dataset, [4, 1, 3])

for local_index in range(len(chosen)):
    original_index = chosen.indices[local_index]
    print(local_index, "->", original_index, "->", chosen[local_index].item())
