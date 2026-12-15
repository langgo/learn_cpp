import torch
from torch import nn

x = torch.tensor([[1., 3.], [5., 7.], [4., 4.]])
use_centered = True
layer = (nn.LayerNorm if use_centered else nn.RMSNorm)(
    2, eps=0.25, elementwise_affine=False
)
result = layer(x)
print("结果", [[round(v, 6) for v in row] for row in result.tolist()])
print("偏移前后相同", torch.allclose(result[0], result[1]))
print("常数行全零", bool((result[-1] == 0).all()))
