import torch

first = torch.tensor([[1., torch.nan, -4.], [torch.nan, -2., 0.]])
second = torch.tensor([[3., 5., torch.nan], [torch.nan, -8., torch.nan]])
merged = torch.fmax(first, second)
print("合并表", merged.tolist())
print("逐行有效数", merged.isfinite().sum(dim=1).tolist())
