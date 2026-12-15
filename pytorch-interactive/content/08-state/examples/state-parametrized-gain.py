import torch
from torch import nn
from torch.nn.utils import parametrize

class Calibration(nn.Module):
    def __init__(self, gain):
        super().__init__()
        self.gain = nn.Parameter(torch.tensor(gain))

    def forward(self, x):
        return self.gain * x

class ExpGain(nn.Module):
    def forward(self, raw):
        return raw.exp()

old = Calibration(4.)
old_weight = old.state_dict()["gain"]
if old_weight <= 0:
    raise ValueError("旧增益必须是正数")

new = Calibration(0.)
parametrize.register_parametrization(new, "gain", ExpGain())
key = "parametrizations.gain.original"
snapshot = {key: old_weight.log()}
print("状态键", list(new.state_dict()))
print("载入", new.load_state_dict(snapshot))
inputs = torch.tensor([1., 3.])
print("有效增益", new.gain.item())
print("预测一致", torch.allclose(old(inputs), new(inputs)))
