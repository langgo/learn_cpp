import torch
from torch import nn

image = torch.tensor([[[[1.0, 2.0, 3.0]]]])
stride = (1, 1)
unfold = nn.Unfold(kernel_size=(1, 2), stride=stride)
fold = nn.Fold(output_size=(1, 3), kernel_size=(1, 2), stride=stride)
summed = fold(unfold(image))
count = fold(unfold(torch.ones_like(image)))
restored = torch.where(count > 0, summed / count.clamp_min(1), -1.0)
print("重叠和", summed.flatten().tolist())
print("覆盖次数", count.flatten().tolist())
print("还原", restored.flatten().tolist())
