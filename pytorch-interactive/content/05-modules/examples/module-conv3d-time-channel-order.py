import torch
from torch import nn

video = torch.tensor([[[[[1., 2.]], [[3., 4.]]],
                       [[[5., 6.]], [[7., 9.]]]]])
per_frame = nn.Conv2d(2, 1, 1, bias=False)
whole = nn.Conv3d(2, 1, 1, bias=False)
with torch.no_grad():
    per_frame.weight.copy_(torch.tensor([2., -1.]).reshape(1, 2, 1, 1))
    whole.weight.copy_(per_frame.weight.unsqueeze(2))

swap_time_channel = True
inputs = video.transpose(1, 2) if swap_time_channel else video
result = whole(inputs)
reference = torch.stack([per_frame(frame) for frame in video.unbind(dim=1)], dim=2)
print("输出形状", tuple(result.shape))
print("两帧分数", result[0, 0, :, 0].tolist())
print("逐帧核对", torch.equal(result, reference))
