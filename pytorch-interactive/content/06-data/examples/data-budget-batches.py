import torch
from torch.utils.data import DataLoader, TensorDataset

def pack(lengths, budget):
    batches = []
    batch = []
    total = 0
    for position, length in enumerate(lengths):
        if length > budget:
            raise ValueError(f"sample {position} exceeds budget")
        if total + length > budget:
            batches.append(batch)
            batch = []
            total = 0
        batch.append(position)
        total += length
    if batch:
        batches.append(batch)
    return batches

lengths = [2, 3, 2, 4, 1, 3]
data = TensorDataset(torch.arange(len(lengths)), torch.tensor(lengths))
batches = pack(lengths, 5)
loader = DataLoader(data, batch_sampler=batches)
print(len(loader))
for positions, sizes in loader:
    print(positions.tolist(), sizes.sum().item())
