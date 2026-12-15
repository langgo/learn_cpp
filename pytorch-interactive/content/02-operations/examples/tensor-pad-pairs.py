import torch
from torch.nn import functional as F

values = torch.tensor([[[1, 2], [3, 4]]])
padding = (0, 1, 1, 0)
expanded = F.pad(values, padding, value=-1)
print("原形状", tuple(values.shape))
print("补边后", tuple(expanded.shape), expanded.tolist())
