import warnings

import torch
from torch import nn


class Score(nn.Module):
    def forward(self, samples):
        if bool(samples.sum() > 0):
            return samples + 1
        return samples - 1


eager = Score()
example = torch.tensor([2.0])
opposite = torch.tensor([-2.0])
use_script = False
with warnings.catch_warnings(record=True) as recorded:
    if use_script:
        artifact = torch.jit.script(eager)
    else:
        artifact = torch.jit.trace(eager, example)

print("捕获到 trace 的数据分支警告",
      any(item.category is torch.jit.TracerWarning for item in recorded))
print("旧产物", artifact(opposite).tolist())
print("普通模块", eager(opposite).tolist())
