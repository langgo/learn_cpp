import torch

bounds = torch.tensor([0.0, 1.0, 3.0])
readings = torch.tensor([0.0, 0.5, 1.0, 3.0])
counts, edges = torch.histogram(readings, bins=bounds)
widths = edges.diff()
mass = counts / counts.sum()
height = mass / widths
print("计数", counts.tolist())
print("桶宽", widths.tolist())
print("占比与密度", mass.tolist(), height.tolist())
print("总面积", (height * widths).sum().item())
