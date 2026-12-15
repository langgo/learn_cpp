import torch
from torch import nn
from torch.nn import functional as F

x = torch.tensor([[[1., 2., 3., 4.]]])
stride = 2
try:
    nn.Conv1d(1, 1, 3, stride=stride, padding="same", bias=False)
except ValueError as error:
    print("same 异常", type(error).__name__)

use_symmetric = False
conv = nn.Conv1d(1, 1, 3, stride=stride, padding=int(use_symmetric), bias=False)
with torch.no_grad():
    conv.weight.copy_(torch.tensor([[[1., 2., 4.]]]))
data = x if use_symmetric else F.pad(x, (0, 1))
print("窗口得分", conv(data).flatten().tolist())
