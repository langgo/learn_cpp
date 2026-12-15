import torch
from torch import nn

source = torch.arange(1., 13.).reshape(1, 2, 2, 3)
conv = nn.Conv2d(2, 1, (2, 1), bias=False)
linear = nn.Linear(4, 1, bias=False)
with torch.no_grad():
    conv.weight.copy_(torch.tensor([[[[1.], [2.]], [[10.], [20.]]]]))
    linear.weight.copy_(conv.weight.flatten(1))
patches = nn.Unfold(kernel_size=(2, 1))(source)
position_first = True
scores = linear(patches.transpose(1, 2) if position_first else patches)
output = scores.transpose(1, 2).reshape(1, 1, 1, 3)
print("块形状与首块", tuple(patches.shape), patches[0, :, 0].tolist())
print("卷积结果", output.tolist(), torch.equal(output, conv(source)))
