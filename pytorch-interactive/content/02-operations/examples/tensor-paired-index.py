import torch

scores = torch.tensor([[10, 20, 30], [40, 50, 60]])
rows = torch.arange(2)
columns = torch.tensor([2, 0])
print(scores[rows, columns].tolist())
print(scores[:, columns].tolist())
