import torch

seed = 11
torch.manual_seed(seed)
first = torch.randperm(8)

torch.manual_seed(11)
replayed = torch.randperm(8)

print("排列可重放", torch.equal(first, replayed))
print("覆盖样本编号 0 到 7", torch.equal(replayed.sort().values, torch.arange(8)))
