import torch
from torch.utils.data import DataLoader, TensorDataset

source = torch.tensor([[1, 2], [3, 4]])
dataset = TensorDataset(source)
use_batch = False
loader = DataLoader(dataset, batch_size=1 if use_batch else None)
returned, = next(iter(loader))
returned[..., 0] = 9
print("读到的数据", returned.tolist())
print("原表", source.tolist())
