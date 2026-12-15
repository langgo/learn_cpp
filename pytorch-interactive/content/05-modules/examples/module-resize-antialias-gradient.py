import torch
from torch.nn import functional as F

pixels = torch.tensor([[[[4., 8., 12., 16.]]]],
                      dtype=torch.float64, requires_grad=True)
use_antialias = False
small = F.interpolate(pixels, size=(1, 2), mode="bilinear",
                      align_corners=False, antialias=use_antialias)
score = small[0, 0, 0, 0]
gradient, = torch.autograd.grad(score, pixels)
print("左格", round(score.item(), 6))
print("原像素梯度", [round(value, 6) for value in gradient.flatten().tolist()])
