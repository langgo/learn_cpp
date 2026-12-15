import torch

readings = torch.tensor([[8, 1, 4, 2], [10, 20, 40, 30]])
lower_middle = readings.median(dim=1).values
ordered = readings.sort(dim=1).values
report = ordered[:, 1:3].float().mean(dim=1)
print(lower_middle.tolist())
print(report.tolist())
