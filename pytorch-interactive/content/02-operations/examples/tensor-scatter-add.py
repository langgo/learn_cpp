import torch

balances = torch.zeros(3, dtype=torch.int64)
accounts = torch.tensor([0, 2, 0])
deltas = torch.tensor([2, 3, 5])
balances.scatter_add_(0, accounts, deltas)
print(balances.tolist())
print(deltas.tolist())
