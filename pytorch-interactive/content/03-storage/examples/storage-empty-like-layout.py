import torch

x = torch.arange(6, dtype=torch.float64).reshape(2, 3).t()
same_layout = torch.empty_like(x).copy_(x)
contiguous = x.new_empty(x.shape).copy_(x)
print("步长", x.stride(), same_layout.stride(), contiguous.stride())

try:
    print("按原布局展平", same_layout.view(-1).tolist())
except RuntimeError as error:
    if "stride" not in str(error):
        raise
    print("原布局不能用 view 展平")

print("连续工作区", contiguous.view(-1).tolist())
same_layout[0, 0] = 99
print("原输入和另一工作区", x[0, 0].item(), contiguous[0, 0].item())
