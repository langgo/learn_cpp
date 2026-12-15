import torch
from torch import nn

labels = torch.arange(9).reshape(3, 3)
image = labels[None, None].float()
mode = "nearest-exact"
small = nn.Upsample(size=(2, 2), mode=mode)(image)
print("源类别", labels.tolist())
print("缩小类别", small[0, 0].to(torch.int64).tolist())
