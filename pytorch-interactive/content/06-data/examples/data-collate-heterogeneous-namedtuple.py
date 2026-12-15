from collections import namedtuple

from torch.utils.data import DataLoader, default_collate

A = namedtuple("A", "temp pressure")
B = namedtuple("B", "pressure temp")
Reading = namedtuple("Reading", "temp pressure")

def by_field(samples):
    normalized = [Reading(item.temp, item.pressure) for item in samples]
    return default_collate(normalized)


normalize = True
rows = [A(10, 100), B(200, 20)]
batch = next(iter(DataLoader(rows, batch_size=2,
                             collate_fn=by_field if normalize else None)))
print("批次类型", type(batch).__name__)
print("温度和压力", batch.temp.tolist(), batch.pressure.tolist())
