import torch
from torch import nn


def migrate(module, state, prefix, local_meta, strict, missing, unexpected, errors):
    # 只查看本子模块的完整旧键和新键。
    old_key = prefix + "percent"
    new_key = prefix + "gain"
    if old_key in state and new_key in state:
        errors.append(f"two versions of {new_key}")
    elif old_key in state:
        state[new_key] = state.pop(old_key) / 100


class Meter(nn.Module):
    def __init__(self):
        super().__init__()
        self.register_buffer("gain", torch.ones(()))
        self.register_load_state_dict_pre_hook(migrate)


service = nn.ModuleDict({"left": Meter(), "right": Meter()})
archive = {"left.percent": torch.tensor(125.), "right.gain": torch.tensor(.5)}
duplicate_key = False
if duplicate_key:
    archive["left.gain"] = torch.tensor(1.25)

try:
    service.load_state_dict(archive, strict=True)
except RuntimeError as error:
    print("同模块新旧键冲突", "two versions of left.gain" in str(error))
else:
    print("新倍率", service["left"].gain.item(), service["right"].gain.item())
