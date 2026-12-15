import torch

readings = torch.tensor([[1, 2, 3], [4, 5, 6]])
offset = torch.tensor([10, 20, 30])
adjusted = readings + offset
print(tuple(adjusted.shape))
print(adjusted.tolist())
