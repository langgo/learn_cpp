import torch
from torch import nn

class Calibrator(nn.Module):
    def __init__(self, offset):
        super().__init__()
        self.register_buffer("offset", offset)

    def forward(self, x):
        return x if self.offset is None else x - self.offset

checkpoint = Calibrator(torch.tensor([1., 2.])).state_dict()
model = Calibrator(None)
allocate = True
if allocate:
    model.offset = torch.zeros_like(checkpoint["offset"])
report = model.load_state_dict(checkpoint, strict=False)
print("缺失", report.missing_keys)
print("未识别", report.unexpected_keys)
print("预测", model(torch.tensor([4., 6.])).tolist())
