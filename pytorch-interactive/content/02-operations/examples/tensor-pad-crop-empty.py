import torch
from torch import nn

wave = torch.tensor([[[10, 11, 12], [20, 21, 22]]])
left = -3
pad = nn.ConstantPad1d((left, 2), -9)
print("裁补结果", pad(wave).tolist())
