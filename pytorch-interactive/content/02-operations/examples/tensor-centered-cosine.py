import torch
from torch.nn import functional as F

a = torch.tensor([[1., 2., 3.]] * 3)
b = torch.tensor([[4., 6., 8.], [8., 6., 4.], [6., 6., 6.]])
raw = F.cosine_similarity(a, b, dim=1)
print("原读数", [round(v, 4) for v in raw.tolist()])

left = a - a.mean(dim=1, keepdim=True)
right = b - b.mean(dim=1, keepdim=True)
valid = (left.square().sum(1) > 0) & (right.square().sum(1) > 0)
centered = a.new_zeros(a.shape[0])
centered[valid] = F.cosine_similarity(left[valid], right[valid], dim=1)
print("去基线", [round(v, 4) for v in centered.tolist()])
print("有效位", valid.tolist())
