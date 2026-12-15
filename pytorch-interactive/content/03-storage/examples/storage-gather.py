import torch

readings = torch.tensor([10, 20, 30])
positions = torch.tensor([0, 2])
chosen = readings[positions]
chosen[0] = 99
print(chosen.tolist())
print(readings.tolist())
