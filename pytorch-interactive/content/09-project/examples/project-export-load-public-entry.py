from io import BytesIO
import torch
from torch import nn

class Scoring(nn.Module):
    def __init__(self):
        super().__init__()
        self.weight = nn.Parameter(torch.tensor([2., -1.]))
        self.register_buffer("shift", torch.tensor(3.))

    def forward(self, data):
        return data @ self.weight + self.shift

source = Scoring()
sample = torch.tensor([[1., 4.], [3., 1.]])
archive = BytesIO()
torch.export.save(torch.export.export(source, (sample,)), archive)
archive.seek(0)
with torch.no_grad():
    source.weight.zero_()
    source.shift.zero_()
artifact = torch.export.load(archive)
bind = True
entry = artifact.module() if bind else artifact.graph_module
print("归档结果", entry(sample).tolist())
print("源模型", source(sample).tolist())
