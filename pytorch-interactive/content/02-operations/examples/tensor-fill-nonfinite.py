import torch

x = torch.tensor([1.0, float("nan"), float("inf"), -float("inf")])
valid = torch.isfinite(x)
print(valid.tolist())

default_fill = torch.nan_to_num(x)
print("默认端点", default_fill[2].item() == torch.finfo(x.dtype).max,
      default_fill[3].item() == torch.finfo(x.dtype).min)
filled = torch.nan_to_num(x, nan=0.0, posinf=0.0, neginf=0.0)
print("清洗", filled.tolist())
