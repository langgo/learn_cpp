import torch
from torch import nn

x = torch.tensor([[[2., 6., 8., 10.]]])
pool = nn.AvgPool1d(3, stride=2, padding=1, ceil_mode=True,
                    count_include_pad=True)
print("池化结果", [round(v, 6) for v in pool(x).flatten().tolist()])
