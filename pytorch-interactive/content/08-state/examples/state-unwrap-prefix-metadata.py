from copy import deepcopy

import torch
from torch import nn
from torch.nn.modules.utils import consume_prefix_in_state_dict_if_present


class OldGauge(nn.Module):
    _version = 1

    def __init__(self):
        super().__init__()
        self.register_buffer("gain", torch.tensor(24.))


class Wrapped(nn.Module):
    _version = 7

    def __init__(self):
        super().__init__()
        self.module = OldGauge()


def migrate_gain(module, state, prefix, local, strict, missing, unexpected, errors):
    key = prefix + "gain"
    if local.get("version") == 1 and key in state:
        state[key] = state[key] / 10


archived = Wrapped().state_dict()
preserve_metadata = True
if preserve_metadata:
    # 复制旧档，别让去前缀改变对照所需的原始元数据。
    prepared = deepcopy(archived)
    consume_prefix_in_state_dict_if_present(prepared, "module.")
else:
    prepared = {key.removeprefix("module."): value for key, value in archived.items()}

target = nn.Module()
target.register_buffer("gain", torch.tensor(0.))
target.register_load_state_dict_pre_hook(migrate_gain)
target.load_state_dict(prepared, strict=True)
metadata = getattr(prepared, "_metadata", {})
print("旧包装和子模块版本", archived._metadata[""]["version"], archived._metadata["module"]["version"])
print("恢复根版本", metadata.get("", {}).get("version"))
print("恢复的 gain", round(target.gain.item(), 1))
