import torch

morning = torch.tensor([[1, 2, 3]])
evening = torch.tensor([[4, 5, 6]])
combined = torch.cat((morning, evening), dim=0)
print(tuple(combined.shape))
print(combined.tolist())
