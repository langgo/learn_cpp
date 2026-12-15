import torch

values = torch.tensor([-3, 3])
ratio = values / 2
print(ratio.tolist(), ratio.dtype)
print(torch.div(values, 2, rounding_mode="trunc").tolist())
