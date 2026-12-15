import torch
from torch import nn

class Alarm(nn.Module):
    def __init__(self, unit):
        super().__init__()
        self.unit = unit
        self.register_buffer("threshold", torch.tensor(5.0))

    def get_extra_state(self):
        return {"unit": self.unit}

    def set_extra_state(self, saved):
        self.unit = saved["unit"]

    def forward(self, pressure):
        kpa = pressure / 1000 if self.unit == "Pa" else pressure
        return kpa > self.threshold

source = Alarm("Pa")
target = Alarm("kPa")
data = torch.tensor([4000.0, 6000.0])
print(target(data).tolist())
target.load_state_dict(source.state_dict())
print(target.unit, target.threshold.item(), target(data).tolist())
