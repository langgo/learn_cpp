import torch
from torch import nn

root = nn.Sequential(nn.Identity())
events = []

def offset_hook(name, amount):
    def change(module, arguments):
        events.append(name)
        return (arguments[0] + amount,)
    return change

root.register_forward_pre_hook(offset_hook("root", 10))
root[0].register_forward_pre_hook(offset_hook("child", 1))

for run in (root, root.forward, root[0].forward):
    events.clear()
    value = run(torch.tensor(3))
    print(events, value.item())
