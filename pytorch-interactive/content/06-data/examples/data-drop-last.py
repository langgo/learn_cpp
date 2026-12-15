import torch
from torch.utils.data import DataLoader

dataset = torch.arange(5)
loader = DataLoader(dataset, batch_size=2, drop_last=False)
batches = [batch.tolist() for batch in loader]

print("batches:", batches)
print("dataset size:", len(dataset))
print("dataset[4]:", dataset[4].item())
