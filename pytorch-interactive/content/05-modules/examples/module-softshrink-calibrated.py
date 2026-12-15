import torch
from torch import nn

calibrate = nn.Linear(2, 2, bias=False)
with torch.no_grad():
    calibrate.weight.copy_(torch.diag(torch.tensor([0.5, 2.])))
shrink = nn.Softshrink(lambd=2.0)
after_calibration = True
layers = (calibrate, shrink) if after_calibration else (shrink, calibrate)
result = nn.Sequential(*layers)(torch.tensor([[-8., 1.], [4., -2.]]))
print("最终读数", result.tolist())
