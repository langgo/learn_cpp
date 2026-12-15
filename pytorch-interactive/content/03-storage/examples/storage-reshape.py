import torch

table = torch.tensor([[1, 2, 3], [4, 5, 6]])
turned = table.transpose(0, 1)
flat = turned.reshape(-1)
print(flat.tolist())
flat[0] = 9
print(turned[0].tolist())
