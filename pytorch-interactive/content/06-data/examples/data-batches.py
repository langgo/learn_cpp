import torch
from torch.utils.data import DataLoader, TensorDataset

readings = torch.tensor([[18, 20], [20, 23], [21, 22]])
labels = torch.tensor([0, 1, 0])
dataset = TensorDataset(readings, labels)

x, y = dataset[0]
print("sample shapes:", tuple(x.shape), tuple(y.shape))

loader = DataLoader(dataset, batch_size=2)
for batch_x, batch_y in loader:
    print("batch shapes:", tuple(batch_x.shape), tuple(batch_y.shape))
    print("batch:", batch_x.tolist(), batch_y.tolist())
