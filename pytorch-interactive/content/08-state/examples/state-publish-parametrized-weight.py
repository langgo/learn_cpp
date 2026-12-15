from copy import deepcopy

import torch
from torch import nn
from torch.nn.utils import parametrize


class Square(nn.Module):
    def forward(self, value):
        return value.square()


def training_layer():
    model = nn.Linear(1, 1, bias=False)
    with torch.no_grad():
        model.weight.fill_(-2.)
    return parametrize.register_parametrization(model, "weight", Square())


use_independent_layer = True
source = training_layer()
target = nn.Linear(1, 1, bias=False)
x = torch.tensor([[2.]])
if use_independent_layer:
    # 只读取计算后有效权重，交给普通发布模型。
    target.load_state_dict({"weight": source.weight.detach().clone()}, strict=True)
else:
    target = deepcopy(source)
    print("两者类型相同", type(target) is type(source))
    parametrize.remove_parametrizations(target, "weight", leave_parametrized=True)
try:
    before = source(x).item()
    print("训练端仍可执行", before)
except AttributeError:
    print("训练端仍可执行", False)
print("发布键和结果", list(target.state_dict()), target(x).item())
