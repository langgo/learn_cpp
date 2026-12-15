from copy import deepcopy

import torch
from torch import nn

source = nn.Linear(1, 1, bias=False)
audit = []
with torch.no_grad():
    source.weight.fill_(2.)

def record(_layer, _args, output):
    audit.append(output.item())


handle = source.register_forward_hook(record)
copy_module = False
if copy_module:
    candidate = deepcopy(source)
else:
    candidate = nn.Linear(1, 1, bias=False)
    candidate.load_state_dict(source.state_dict())
handle.remove()

with torch.no_grad():
    print("候选分数", candidate(torch.tensor([[3.]])).item())
    print("旧日志", audit)
    candidate.weight.fill_(1.)
print("两份权重", source.weight.item(), candidate.weight.item())
