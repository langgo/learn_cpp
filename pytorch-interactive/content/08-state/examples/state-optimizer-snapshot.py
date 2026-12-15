from copy import deepcopy
import torch

def build():
    w = torch.nn.Parameter(torch.tensor(0.0))
    opt = torch.optim.SGD([w], lr=0.25, momentum=0.5)
    return w, opt

def advance(w, opt):
    opt.zero_grad()
    (0.5 * (w - 1).square()).backward()
    opt.step()

w, opt = build()
advance(w, opt)
weight = w.detach().clone()
linked = opt.state_dict()
snapshot = deepcopy(linked)

advance(w, opt)
print("连续权重", w.item())

for state in (linked, snapshot):
    new, resumed = build()
    with torch.no_grad():
        new.copy_(weight)
    resumed.load_state_dict(state)
    print("恢复起点", new.item(), resumed.state[new]["momentum_buffer"].item())
    advance(new, resumed)
    print("恢复下一步", new.item())
