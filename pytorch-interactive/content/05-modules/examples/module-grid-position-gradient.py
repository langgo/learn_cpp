import torch
from torch.nn import functional as F

image = torch.tensor([[[[0., 4., 8.], [0., 4., 8.]]]])
mode = "bilinear"
for position in (0., -0.25):
    x = torch.tensor(position, requires_grad=True)
    grid = torch.stack((x, x.new_zeros(()))).reshape(1, 1, 1, 2)
    value = F.grid_sample(image, grid, mode=mode, align_corners=True)
    grad, = torch.autograd.grad(value.sum(), x)
    print("坐标、值、坐标梯度", position, value.item(), grad.item())
