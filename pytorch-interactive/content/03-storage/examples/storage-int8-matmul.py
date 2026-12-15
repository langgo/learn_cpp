import torch

orders = torch.ones(128, 1, dtype=torch.int8)
widen = True
left = orders.long() if widen else orders
joint = left.T @ left

print("原列合计", orders.sum().item(), orders.sum().dtype)
print("共同次数", joint.item(), joint.dtype)
print("转为 int64 后", joint.long().item())
