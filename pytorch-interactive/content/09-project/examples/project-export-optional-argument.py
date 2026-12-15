from io import BytesIO

import torch
from torch import nn


class Score(nn.Module):
    def forward(self, readings, adjustment):
        if adjustment is None:
            return .5 * readings
        return readings - adjustment


def publish(example):
    archive = BytesIO()
    program = torch.export.export(Score(), example)
    torch.export.save(program, archive)
    archive.seek(0)
    return torch.export.load(archive).module()


readings = torch.tensor([4., 8.])
adjustment = torch.tensor([0., 3.])
without_adjustment = publish((readings, None))
with_adjustment = publish((readings, adjustment))
select_by_request = True

# 仅按请求类型选用对应产物。
selected = with_adjustment if select_by_request else without_adjustment
print("普通", without_adjustment(readings, None).tolist())
print("本次校准", selected(readings, adjustment).tolist())
print("另一次校准", selected(readings, torch.tensor([1., 2.])).tolist())
