import torch
from torch import nn

readings = torch.tensor([[[1.0, 2.0, 4.0, 8.0, 16.0, 32.0, 64.0]]])
dilated = nn.Conv1d(1, 1, kernel_size=3, dilation=2, bias=False)
strided = nn.Conv1d(1, 1, kernel_size=3, stride=2, bias=False)
with torch.no_grad():
    dilated.weight.fill_(1)
    strided.weight.fill_(1)
    print("窗内隔项", dilated(readings).flatten().tolist())
    print("窗口隔项移动", strided(readings).flatten().tolist())
    print("各自输出长度", dilated(readings).shape[-1], strided(readings).shape[-1])
