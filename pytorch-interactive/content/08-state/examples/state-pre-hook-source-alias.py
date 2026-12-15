import torch
from torch import nn

archive = {"weight": torch.tensor([[200.]])}
write_in_place = False

def convert(_module, state, prefix, *extra):
    key = prefix + "weight"
    if write_in_place:
        state[key].div_(100)
    else:
        state[key] = state[key] / 100


for _ in range(2):
    target = nn.Linear(1, 1, bias=False)
    handle = target.register_load_state_dict_pre_hook(convert)
    try:
        target.load_state_dict(archive)
    finally:
        handle.remove()
    print("评分", round(target(torch.tensor([[3.]])).item(), 4))
print("旧档剩余权重", round(archive["weight"].item(), 4))
