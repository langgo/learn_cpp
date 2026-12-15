import torch
from torch import nn

signal = torch.tensor([[[0., 20.]]])
upsample = nn.Upsample(size=4, mode="linear", align_corners=True)
result = upsample(signal)
print("输出形状", tuple(result.shape))
print("读数", [round(v, 4) for v in result.flatten().tolist()])
