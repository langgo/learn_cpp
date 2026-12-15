from io import BytesIO

import torch
from torch import nn

saved = nn.Linear(2, 1)
with torch.no_grad():
    saved.weight.copy_(torch.tensor([[2., -1.]]))
    saved.bias.zero_()

archive = BytesIO()
torch.save(saved.state_dict(), archive)
archive.seek(0)
weights = torch.load(archive, map_location="cpu", weights_only=True)

target = nn.LazyLinear(1)
warm_input = None
if warm_input is not None:
    target(warm_input)

target.load_state_dict(weights)
print("首次推理前权重形状", tuple(target.weight.shape))
print("预测", target(torch.tensor([[5., 3.]])).tolist())
