import torch

readings = torch.tensor([[2, 4, 6], [3, 5, 7]])
selected = readings > 4
print(selected.tolist())
print(readings[selected].tolist())
