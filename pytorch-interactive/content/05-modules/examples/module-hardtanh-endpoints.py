import torch
from torch import nn

use_where = False
x = torch.tensor([-2., -1., 0., 1., 2.], requires_grad=True)
if use_where:
    v = torch.where(x < -1, -1., x)
    y = torch.where(v > 1, 1., v)
else:
    y = nn.Hardtanh(-1., 1.)(x)
y.sum().backward()
print("输出", y.tolist())
print("输入梯度", x.grad.tolist())
