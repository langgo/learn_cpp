import torch
from torch import nn

coded = torch.arange(1, 9).reshape(1, 4, 1, 2)
height, width = coded.shape[-2:]
arrange = nn.PixelShuffle(2)
image = arrange(coded)
print("形状", tuple(image.shape))
print("还原像素", image[0, 0].tolist())
