from copy import deepcopy

import torch
from torch import nn

def new_layer():
    return nn.Sequential(nn.BatchNorm1d(1, momentum=None))

source = new_layer()
source[0].running_mean.fill_(10.)
source[0].num_batches_tracked.fill_(3)
state = deepcopy(source.state_dict())
del state["0.num_batches_tracked"]

mark_as_legacy = True
if mark_as_legacy:
    state._metadata["0"]["version"] = 1

target = new_layer()
try:
    target.load_state_dict(state)
except RuntimeError as error:
    print("加载拒绝", "num_batches_tracked" in str(error))
else:
    print("载入计数", target[0].num_batches_tracked.item())
    target(torch.tensor([[2.], [6.]]))
    print("下一批后均值", target[0].running_mean.item())
