import torch
from torch.utils.data import DataLoader
from torch.utils.data._utils.collate import collate, default_collate_fn_map


class Reading:
    def __init__(self, raw):
        self.raw = raw


class Tenths(Reading):
    pass


class VendorTenths(Tenths):
    pass


def whole(batch, *, collate_fn_map):
    return torch.tensor([item.raw for item in batch])


def tenths(batch, *, collate_fn_map):
    return torch.tensor([item.raw for item in batch]) / 10


precise_first = True
# 只为这两个加载器定义扩展处理器，普通类型仍走默认映射。
handlers = {Tenths: tenths, Reading: whole} if precise_first else {Reading: whole, Tenths: tenths}
local_map = {**default_collate_fn_map, **handlers}

for kind in (Tenths, VendorTenths):
    rows = [{"value": kind(120)}, {"value": kind(150)}]
    loader = DataLoader(rows, batch_size=2, collate_fn=lambda batch: collate(batch, collate_fn_map=local_map))
    print(kind.__name__, next(iter(loader))["value"].tolist())
