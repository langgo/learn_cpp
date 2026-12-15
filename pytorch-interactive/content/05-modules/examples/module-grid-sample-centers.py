import torch
from torch.nn import functional as F

# 形状为 (批次, 通道, 高度, 宽度)。
image = torch.tensor([[[[2., 6., 10.], [20., 24., 28.]]]])
points = torch.tensor([[-0.5, 0.], [0., 0.], [2., 1.]])
height, width = image.shape[-2:]
# grid 的末轴顺序为 (x, y)，分别使用宽度和高度。
grid = (2 * (points + 0.5) / torch.tensor([width, height]) - 1).reshape(1, 1, 3, 2)
padding = "zeros"
samples = F.grid_sample(image, grid, mode="bilinear",
                        padding_mode=padding, align_corners=False)
print("归一化 x", [round(v, 4) for v in grid[0, 0, :, 0].tolist()])
print("采样", samples.flatten().tolist())
