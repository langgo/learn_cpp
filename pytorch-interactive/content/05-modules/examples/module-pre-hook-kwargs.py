import torch
from torch import nn


class Score(nn.Module):
    def forward(self, *, reading):
        return 2 * reading


def convert(_module, args, kwargs):
    meters = kwargs["reading"] / 100
    return args, {**kwargs, "reading": meters}


model = Score()
reading = torch.tensor(125.)
enable_conversion = True
if enable_conversion:
    handle = model.register_forward_pre_hook(convert, with_kwargs=True)
else:
    handle = model.register_forward_pre_hook(lambda _module, args: print("位置参数数", len(args)))
try:
    print("挂钩子时", model(reading=reading).item())
finally:
    handle.remove()
print("拆钩子后", model(reading=reading).item())
