import torch
from torch import nn


class Calibration(nn.Module):
    def __init__(self, one_buffer):
        super().__init__()
        start = torch.tensor(2., dtype=torch.float32)
        self.register_buffer("gain", start)
        self.one_buffer = one_buffer
        if not one_buffer:
            self.register_buffer("panel_gain", start)

    def forward(self, sample):
        return self.gain * sample

    def panel(self):
        return self.gain if self.one_buffer else self.panel_gain


one_buffer = True
for dtype in (torch.float32, torch.float64):
    model = Calibration(one_buffer).to(dtype=dtype)
    model.gain.add_(3)
    displayed = model.panel()
    print(dtype, "评分", model(torch.tensor(2., dtype=dtype)).item(),
          "面板", displayed.item(), "同一对象", displayed is model.gain)
