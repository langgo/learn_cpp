import torch
from torch.utils.data import ConcatDataset, DataLoader, TensorDataset

morning = TensorDataset(torch.tensor([11, 12, 13]), torch.tensor([0, 1, 1]))
evening = TensorDataset(torch.tensor([21, 22]), torch.tensor([1, 0]))
combined = ConcatDataset([morning, evening])

for features, labels in DataLoader(combined, batch_size=4, shuffle=False):
    print(features.tolist(), labels.tolist())
