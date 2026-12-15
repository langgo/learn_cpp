import torch
from torch import nn

x = torch.tensor([[[1., 2.], [3., 4.]]])
per_channel = nn.GroupNorm(1, 2)
per_position = nn.LayerNorm((2, 2))
local_gain = 2.
with torch.no_grad():
    per_channel.weight.copy_(torch.tensor([2., 3.]))
    per_position.weight.copy_(torch.tensor([[2., local_gain], [3., 3.]]))
    a = per_channel(x)
    b = per_position(x)
print("增益形状", tuple(per_channel.weight.shape), tuple(per_position.weight.shape))
print("第二个时刻", round(a[0, 0, 1].item(), 6), round(b[0, 0, 1].item(), 6))
print("整体接近", torch.allclose(a, b))
