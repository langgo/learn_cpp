from contextlib import nullcontext

import torch
from torch import nn
from torch.nn.utils import parametrize


class Square(nn.Module):
    def __init__(self):
        super().__init__()
        self.calls = 0

    def forward(self, value):
        self.calls += 1
        return value.square()


layer = nn.Linear(1, 1, bias=False)
with torch.no_grad():
    layer.weight.fill_(2.)
transform = Square()
parametrize.register_parametrization(layer, "weight", transform)
# 注册会试算一次。后面的计数只看实际请求。
transform.calls = 0

cache_each_request = True
with torch.no_grad(), (nullcontext() if cache_each_request else parametrize.cached()):
    for request in (1, 2):
        with (parametrize.cached() if cache_each_request else nullcontext()):
            pair = [layer(torch.tensor([[value]])).item() for value in (1., 3.)]
        print("请求、分数、变换数", request, pair, transform.calls)
        # 模拟两次请求之间更新可训练的原参数。
        layer.parametrizations.weight.original.fill_(3.)
