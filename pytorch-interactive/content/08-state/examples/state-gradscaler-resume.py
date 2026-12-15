import torch
from torch import nn

def advance(value, opt, scaler, factor):
    opt.zero_grad()
    scaler.scale(value * factor).backward()
    scaler.step(opt)
    scaler.update()
    return value.item(), scaler.get_scale()

def make_scaler(scale):
    return torch.amp.GradScaler("cpu", init_scale=scale, growth_interval=2)

p = nn.Parameter(torch.zeros(()))
sgd = torch.optim.SGD([p], lr=0.25)
scaler = make_scaler(8)
print("保存前", advance(p, sgd, scaler, 2.0))
snapshot = scaler.state_dict()

other = nn.Parameter(p.detach().clone())
other_sgd = torch.optim.SGD([other], lr=0.25)
restored = make_scaler(scaler.get_scale())
restore_all = True
if restore_all:
    restored.load_state_dict(snapshot)
print("再次有限", advance(other, other_sgd, restored, 2.0))
print("遇到无穷", advance(other, other_sgd, restored, float("inf")))
