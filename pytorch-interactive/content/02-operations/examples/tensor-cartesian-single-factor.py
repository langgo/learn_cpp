import torch

a = torch.tensor([4, 8])
b = torch.tensor([10, 20])
choices = (a,)
raw = torch.cartesian_prod(*choices)
table = raw.reshape(-1, len(choices))
print("原形状", tuple(raw.shape))
print("组合表", tuple(table.shape), table.tolist())
