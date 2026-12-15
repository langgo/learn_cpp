import torch

nan = float("nan")
rows = torch.tensor([[9., nan, 1., 5.], [2., nan, 6., nan], [nan, nan, nan, nan]])
average_middle = True
counts = (~rows.isnan()).sum(dim=1)
if average_middle:
    value = torch.nanquantile(rows, 0.5, dim=1, interpolation="linear")
else:
    value = torch.nanmedian(rows, dim=1).values
print("有效数", counts.tolist())
print("中位数", value.tolist())
