import math
import torch

values = torch.tensor([2., 9., 12., 15.])
q = 0.75
ordered = values.sort().values
ix = math.ceil(q * ordered.numel()) - 1
print("最近秩", ordered[ix].item())
print("higher", torch.quantile(values, q, interpolation="higher").item())
