import io

import torch
from torch import nn

baseline = {"weight": torch.tensor([[2.]])}
candidate = {"weight": torch.tensor([[5.]])}
bundle = True
stream = io.BytesIO()
if bundle:
    torch.save({"baseline": baseline, "candidate": candidate}, stream)
else:
    torch.save(baseline, stream)
    torch.save(candidate, stream)

stream.seek(0)
archive = torch.load(stream, map_location="cpu", weights_only=True)
print("读回的键", list(archive))

states = [archive["baseline"], archive["candidate"]] if bundle else [archive]
for state in states:
    layer = nn.Linear(1, 1, bias=False)
    layer.load_state_dict(state)
    print("恢复的评分", layer(torch.tensor([[2.]])).item())
