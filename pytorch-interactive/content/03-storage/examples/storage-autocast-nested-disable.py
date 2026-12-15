import torch

values = torch.tensor([[1., 1. + 2**-8]])
weights = torch.tensor([[1.], [-1.]])
protect = True

with torch.autocast("cpu", dtype=torch.bfloat16):
    with torch.autocast("cpu", enabled=not protect):
        result = (values @ weights).float()
    following = values @ weights

print("接口结果", result.item(), result.dtype)
print("外层下一次计算", following.dtype)
