import torch

table = torch.tensor([[1, 2, 3], [4, 5, 6]])
turned = table.transpose(0, 1)
print(tuple(turned.shape))
print(turned.stride(), turned.is_contiguous())
print(turned[0].tolist())
