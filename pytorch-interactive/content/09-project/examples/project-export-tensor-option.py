import torch
from torch import nn

class StaticOption(nn.Module):
    def forward(self, x, clip):
        return x.clamp_min(0) if clip else x

class TensorOption(nn.Module):
    def forward(self, x, clip):
        return torch.where(clip, x.clamp_min(0), x)

inputs = torch.tensor([-3., 2.])
with_tensor = True
model = TensorOption() if with_tensor else StaticOption()
as_input = torch.tensor if with_tensor else bool
bundle = torch.export.export(model, (inputs, as_input(True)))
serve = bundle.module()

for flag in (True, False):
    try:
        print("运行", flag, serve(inputs, as_input(flag)).tolist())
    except AssertionError as error:
        print("输入约束", type(error).__name__, str(error))
