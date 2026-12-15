import torch

samples = torch.tensor([[1, 2], [3, 4]])
weight = torch.tensor([[2], [10]])
score = samples @ weight
print(tuple(score.shape))
print(score.tolist())
