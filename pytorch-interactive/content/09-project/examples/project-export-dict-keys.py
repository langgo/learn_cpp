from io import BytesIO

import torch
from torch import nn


class Score(nn.Module):
    def forward(self, inputs):
        return inputs["temperature"] - inputs["baseline"]


sample = {"temperature": torch.tensor([5.]), "baseline": torch.tensor([2.])}
archive = BytesIO()
torch.export.save(torch.export.export(Score(), (sample,)), archive)
archive.seek(0)
model = torch.export.load(archive).module()
key = "baseline"
request = {key: torch.tensor([2.]), "temperature": torch.tensor([5.])}
print("分数", model(request).tolist())
