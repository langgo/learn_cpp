from copy import deepcopy

import torch
from torch import nn

def make(dtype):
    layer = nn.Linear(1, 1, bias=False, dtype=dtype)
    with torch.no_grad():
        layer.weight.fill_(1.)
    return layer, torch.optim.Adam(layer.parameters(), lr=0.1)

def step(module, optimizer):
    sample = torch.ones(1, 1, dtype=module.weight.dtype)
    optimizer.zero_grad()
    module(sample).sum().backward()
    optimizer.step()

model, opt = make(torch.float32)
step(model, opt)
saved_model, saved_opt = deepcopy((model.state_dict(), opt.state_dict()))
restore = True
if restore:
    model, opt = make(torch.float64)
    model.load_state_dict(saved_model)
    opt.load_state_dict(saved_opt)
else:
    model.double()

history = opt.state[model.weight]
print("参数、一阶矩、二阶矩", model.weight.dtype, history["exp_avg"].dtype,
      history["exp_avg_sq"].dtype)
print("当前步数", int(history["step"].item()))
step(model, opt)
print("更新后权重、步数", round(model.weight.item(), 6), int(history["step"].item()))
