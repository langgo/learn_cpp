import torch
from torch import nn

def create():
    p = nn.Parameter(torch.ones(()))
    opt = torch.optim.SGD([p], lr=0.25)
    scaler = torch.amp.GradScaler("cpu", init_scale=8.)
    return p, opt, scaler

p, opt, scaler = create()
scaler.scale(p.square()).backward()
after_unscale = False
if after_unscale:
    scaler.unscale_(opt)
saved = (p.detach().clone(), p.grad.clone(), opt.state_dict(), scaler.state_dict())

resumed, next_opt, next_scaler = create()
with torch.no_grad():
    resumed.copy_(saved[0])
resumed.grad = saved[1]
next_opt.load_state_dict(saved[2])
next_scaler.load_state_dict(saved[3])
next_scaler.scale(torch.ones(()))
next_scaler.step(next_opt)
next_scaler.update()

print("存档梯度与倍率", p.grad.item(), scaler.get_scale())
print("续步后的参数", resumed.item())
