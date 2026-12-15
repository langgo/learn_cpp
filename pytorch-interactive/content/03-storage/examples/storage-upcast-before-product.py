import torch

quantity = torch.tensor([20000, 12000], dtype=torch.int16)
unit = torch.tensor([4, 5], dtype=torch.int16)
short = quantity * unit
wider = quantity.to(torch.int64) * unit.to(torch.int64)
print("窄乘积", short.tolist(), short.dtype)
total = short.sum()
print("窄乘积的默认归约", total.item(), total.dtype)
print("宽乘积", wider.tolist(), wider.dtype)
print("最终总额", wider.sum().item(), wider.sum().dtype)
