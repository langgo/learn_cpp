import torch
from torch.utils.data import TensorDataset

readings = torch.tensor([[18, 20], [20, 23], [21, 22]])
labels = torch.tensor([0, 1, 0])
dataset = TensorDataset(readings, labels)

sample_index = 1
x, y = dataset[sample_index]
print("samples:", len(dataset))
print("readings:", x.tolist(), "label:", y.item())
