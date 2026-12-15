from dataclasses import dataclass

import torch
from torch.utils.data import DataLoader
from torch.utils.data._utils.collate import collate, default_collate_fn_map


@dataclass
class Reading:
    value: int


def raw(batch, *, collate_fn_map=None):
    return torch.tensor([item.value for item in batch])


def scaled(batch, *, collate_fn_map=None):
    return raw(batch) * 10


local_rule = True
records = [Reading(n) for n in (1, 2, 3, 4)]
registry_before = default_collate_fn_map.copy()
try:
    default_collate_fn_map[Reading] = raw
    loader = DataLoader(
        records, batch_size=2,
        collate_fn=(lambda batch: collate(batch, collate_fn_map={Reading: raw})) if local_rule else None,
    )
    iterator = iter(loader)
    print("首批", next(iterator).tolist())
    default_collate_fn_map[Reading] = scaled
    print("次批", next(iterator).tolist())
finally:
    default_collate_fn_map.clear()
    default_collate_fn_map.update(registry_before)
