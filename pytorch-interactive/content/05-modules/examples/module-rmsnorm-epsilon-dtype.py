import torch
from torch import nn

fixed_epsilon = True
eps = 1.e-8 if fixed_epsilon else None
for dtype in (torch.float32, torch.float64):
    x = torch.tensor([[3.e-6, 4.e-6]], dtype=dtype)
    layer = nn.RMSNorm(2, eps=eps, dtype=dtype)
    with torch.no_grad():
        layer.weight.copy_(torch.tensor([2., 1.], dtype=dtype))
        out = layer(x)
    print(dtype, [round(value, 6) for value in out[0].tolist()])
