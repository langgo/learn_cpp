from collections import namedtuple

import torch
from torch.utils.data import DataLoader

Reading = namedtuple("Reading", "signal station label")
rows = [(torch.tensor([2., 4.]), "north", 1), (torch.tensor([6., 8.]), "south", 0)]
named = True
source = [Reading(*row) for row in rows] if named else rows
batch = next(iter(DataLoader(source, batch_size=2)))

print("容器类型", type(batch).__name__)
print("可按名称访问", hasattr(batch, "signal"))
print("字段", batch[0].tolist(), batch[1], batch[2].tolist())
