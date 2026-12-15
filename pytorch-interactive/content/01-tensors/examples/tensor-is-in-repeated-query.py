import torch

queries = torch.tensor([3, 7, 3])
allow = torch.cat((torch.arange(20, 40), torch.tensor([7])))
assume_unique = False
matched = torch.isin(queries, allow, assume_unique=assume_unique)
print("是否命中", matched.tolist())
