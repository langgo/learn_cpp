import torch

x = torch.tensor([[-1, 99], [-1, 99]])
lower = torch.tensor([0, 10])
upper = torch.tensor([5, 20])
print("按列广播", torch.clamp(x, min=lower, max=upper).tolist())

rows = torch.clamp(x, min=lower[:, None], max=upper[:, None])
print("按行广播", rows.tolist())

if (lower > upper).any().item():
    raise ValueError("请求给出的下限高于上限")
print("上下限合法")
