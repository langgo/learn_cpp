import torch

lower = torch.tensor([1.0007, -1.0012, 1.])
upper = torch.tensor([1.0012, -1.0007, 1.001953125])
low, high = lower.half(), upper.half()
outward = True
if outward:
    below = torch.nextafter(low, torch.full_like(low, -torch.inf))
    above = torch.nextafter(high, torch.full_like(high, torch.inf))
    low = torch.where(low.float() > lower, below, low)
    high = torch.where(high.float() < upper, above, high)

covers = (low.float() <= lower) & (high.float() >= upper)
print("归档下界", low.tolist())
print("归档上界", high.tolist())
print("仍覆盖原区间", covers.tolist())
