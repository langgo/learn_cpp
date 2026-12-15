import torch

one = torch.tensor([1, 2, 3])
two = torch.tensor([4, 5, 6])
batch = torch.stack((one, two), dim=0)
print(tuple(batch.shape))
print(batch.tolist())
