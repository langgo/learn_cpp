import torch
from torch import nn

image = torch.arange(1., 16.).reshape(1, 1, 3, 5)
image[0, 0, 1, 3] = 0
pool = nn.MaxPool2d(kernel_size=2, stride=2, return_indices=True)
values, positions = pool(image)
print("池化值", values.flatten().tolist())
print("平面索引", positions.flatten().tolist())

unpool = nn.MaxUnpool2d(kernel_size=2, stride=2)
marked = unpool(values, positions, output_size=image.shape)
print("热图形状", tuple(marked.shape))
print("峰值坐标", marked[0, 0].nonzero().tolist())
print("保留值", marked[marked != 0].tolist())
