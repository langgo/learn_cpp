import torch
from torch import nn

waveforms = torch.tensor([[1., 3.], [7., 3.]])
layer = nn.InstanceNorm1d(num_features=1, affine=True, eps=0).eval()
with torch.no_grad():
    layer.weight.fill_(2.)
    layer.bias.fill_(3.)

# 客户端提供 (批次, 时间)。补齐模块要求的通道轴。
add_channel = True
batch = waveforms.unsqueeze(1) if add_channel else waveforms
with torch.no_grad():
    scores = layer(batch)
result = scores.squeeze(1)
print(tuple(batch.shape), tuple(result.shape), result.tolist())
