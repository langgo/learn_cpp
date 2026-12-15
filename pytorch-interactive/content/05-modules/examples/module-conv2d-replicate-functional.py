import torch
from torch import nn
from torch.nn import functional as F

layer = nn.Conv2d(2, 2, 3, padding=1, padding_mode="replicate", groups=2, bias=False)
with torch.no_grad():
    layer.weight.zero_()
    layer.weight[0, 0, 0, 0] = 1.
    layer.weight[1, 0, 2, 2] = 1.

image = torch.tensor([[[[1., 2.], [3., 4.]], [[10., 20.], [30., 40.]]]])
copy_edge = True


def replacement(module, data):
    ph, pw = module.padding
    # F.pad 先给列补边，再给行补边。
    filled = F.pad(data, (pw, pw, ph, ph), mode=module.padding_mode if copy_edge else "constant")
    return F.conv2d(filled, module.weight, module.bias, module.stride, 0, module.dilation, module.groups)


actual = replacement(layer, image)
print("显式结果", actual[0].tolist())
print("与模块相同", torch.equal(actual, layer(image)))
