import torch
from torch import nn

model = nn.Linear(2, 1, bias=False)
probe = torch.tensor([[2., 3.]])
restart_worker_scope = True

with torch.no_grad():
    model.weight.copy_(torch.tensor([[1., 2.]]))
    with torch.autocast("cpu", dtype=torch.bfloat16):
        old = model(probe)
        model.weight.copy_(torch.tensor([[3., 4.]]))
        # 仅本次探针不读取现有转换缓存。
        with torch.autocast("cpu", dtype=torch.bfloat16, cache_enabled=False):
            diagnostic = model(probe)
        ordinary = model(probe)
    if restart_worker_scope:
        with torch.autocast("cpu", dtype=torch.bfloat16):
            ordinary = model(probe)
    reference = model(probe)

print("旧值、探针和常规", old.item(), diagnostic.item(), ordinary.item())
print("常规精度与验收", ordinary.dtype, ordinary.float().equal(reference))
