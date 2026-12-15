from copy import deepcopy
import torch
from torch import nn

class Counter(nn.Module):
    def __init__(self):
        super().__init__()
        self.register_buffer("total", torch.zeros(()))

    def forward(self, data):
        self.total.add_(data.sum())
        return data + self.total

original = Counter()
isolated = True
source = deepcopy(original) if isolated else original
exported = torch.export.export(source, (torch.tensor([2.]),)).module()

for value in (2., 5.):
    x = torch.tensor([value])
    first = original(x).item()
    before_exported = exported.total.item()
    second = exported(x).item()
    print("两个分数、导出执行前累计量", first, second, before_exported)
    print("两端当前状态", original.total.item(), exported.total.item())
