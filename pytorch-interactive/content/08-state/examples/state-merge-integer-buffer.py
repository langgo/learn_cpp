import torch
from torch import nn

model = nn.Module()
model.weight = nn.Parameter(torch.zeros(2))
model.register_buffer("offset", torch.tensor(0.0))
model.register_buffer("updates", torch.tensor(0))

old = dict(weight=torch.tensor([2., 6.]), offset=torch.tensor(1.), updates=torch.tensor(3))
new = dict(weight=torch.tensor([10., 2.]), offset=torch.tensor(5.), updates=torch.tensor(8))

def blend(key):
    return 0.25 * old[key] + 0.75 * new[key]

merged = {key: blend(key) for key in ("weight", "offset")}
merged["updates"] = new["updates"].clone()
model.load_state_dict(merged)
result = model.weight @ torch.tensor([3.0, 1.0]) + model.offset
print("预测", result.item())
print("待加载值", merged["updates"].item(), merged["updates"].dtype)
print("实际计数", model.updates.item(), model.updates.dtype)
