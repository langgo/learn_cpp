import torch
from torch import nn

image = torch.tensor([[[[1., 2., 4.], [8., 16., 32.]]]])
grid_size = (2, 3)
pool = nn.AdaptiveAvgPool2d(grid_size)
head = nn.Linear(6, 1, bias=False)
with torch.no_grad():
    head.weight.zero_()
    head.weight[0, 0] = 1
    grid = pool(image)
    features = grid.flatten(1)
    print("网格形状", tuple(grid.shape))
    print("特征", features[0].tolist())
    print("评分", head(features).item())
