import math

import torch
from torch import nn

readings = torch.tensor([[[3., 4., 6., 8.]]])
width = 2
window_norm = nn.LPPool1d(norm_type=2, kernel_size=width, stride=width)(readings)
convert_to_rms = True
# 均方根的分母在开平方里，所以对范数除以窗口长度的平方根。
reported = window_norm / math.sqrt(width) if convert_to_rms else window_norm
print("池化范数", window_norm.flatten().tolist())
print("发布值", [round(value, 3) for value in reported.flatten().tolist()])
