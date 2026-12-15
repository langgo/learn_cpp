from io import BytesIO

import torch
from torch import nn

model = nn.Linear(1, 1, bias=False)
with torch.no_grad():
    model.weight.fill_(3.0)

archive = BytesIO()
torch.save(model.state_dict(), archive)
archive.seek(0)
state = torch.load(archive, map_location="cpu", weights_only=True)

restored = nn.Linear(1, 1, bias=False)
with torch.no_grad():
    restored.weight.zero_()
restored.load_state_dict(state)
print("权重设备:", state["weight"].device)
print("模型中的权重:", restored.weight.item())
