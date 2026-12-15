import torch
from torch.utils.data import DataLoader, Subset, TensorDataset

readings = torch.tensor([10., 20., 30., 40.])
labels = torch.tensor([1, 0, 1, 0])
dataset = TensorDataset(readings, labels)
use_subset = True
source = Subset(dataset, [1, 2, 3]) if use_subset else dataset[1:4]
print("加载来源", type(source).__name__, len(source))
for values, kinds in DataLoader(source, batch_size=2, shuffle=False):
    print(values.tolist(), kinds.tolist(), kinds.dtype)
