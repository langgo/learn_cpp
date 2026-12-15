import torch

samples = torch.tensor([[[1, 2], [3, 4]], [[2, 0], [5, 1]]])
weight = torch.tensor([[1], [2]])
score = samples @ weight
print(tuple(score.shape))
print(score.squeeze(-1).tolist())
