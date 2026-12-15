import io

import torch
from torch import nn

stream = io.BytesIO()
torch.save({"weight": torch.tensor([[2.]])}, stream)
stream.seek(0)

with torch.inference_mode():
    cached = torch.load(stream, map_location="cpu", weights_only=True)
print("缓存是推理张量", torch.is_inference(cached["weight"]))

resumed = nn.Linear(1, 1, bias=False)
copy_values = True
resumed.load_state_dict(cached, strict=True, assign=not copy_values)
print("训练参数是推理张量", torch.is_inference(resumed.weight))

sample = torch.tensor([[1.]])
opt = torch.optim.SGD(resumed.parameters(), lr=.25)
print("更新前", resumed.weight.item())
resumed(sample).square().mean().backward()
opt.step()
print("更新后", resumed.weight.item(), "缓存", cached["weight"].item())
