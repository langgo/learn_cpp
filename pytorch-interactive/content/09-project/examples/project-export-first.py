import torch
from torch import nn

class Score(nn.Module):
    def forward(self, readings):
        return 2 * readings + 1

model = Score()
example = torch.tensor([[1.0], [2.0]])
program = torch.export.export(model, (example,))
run = program.module()

actual = torch.tensor([[3.0], [4.0]])
print("原模块", model(actual).flatten().tolist())
print("导出模块", run(actual).flatten().tolist())
