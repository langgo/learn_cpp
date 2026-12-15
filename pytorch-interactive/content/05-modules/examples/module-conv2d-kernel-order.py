import torch
from torch import nn

image = torch.tensor([[[[1., 3., 5.], [2., 4., 6.]]]])
template = torch.tensor([[2., 1.], [0., -1.]])
kernel = template.flip((0, 1))
conv = nn.Conv2d(1, 1, kernel_size=2, bias=False)
with torch.no_grad():
    conv.weight.copy_(kernel.reshape(1, 1, 2, 2))
print("实际权重", conv.weight[0, 0].tolist())
print("窗口输出", conv(image)[0, 0].tolist())
