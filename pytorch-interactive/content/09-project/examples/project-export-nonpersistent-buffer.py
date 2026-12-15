from io import BytesIO

import torch
from torch import nn


class Score(nn.Module):
    def __init__(self, offset):
        super().__init__()
        self.weight = nn.Parameter(torch.tensor(2.))
        self.register_buffer("offset", torch.tensor(offset), persistent=False)

    def forward(self, values):
        return self.weight * values + self.offset


source = Score(3.)
readings = torch.tensor([2., 4.])
weights = BytesIO()
torch.save(source.state_dict(), weights)
weights.seek(0)
restored_weights = torch.load(weights, weights_only=True)

program = BytesIO()
torch.export.save(torch.export.export(source, (readings,)), program)
program.seek(0)
exported = torch.export.load(program).module()

load_offset_config = False
eager = Score(3. if load_offset_config else 0.)
eager.load_state_dict(restored_weights, strict=True)
print("权重键", list(restored_weights))
print("普通档", eager(readings).tolist())
print("导出档", exported(readings).tolist())
