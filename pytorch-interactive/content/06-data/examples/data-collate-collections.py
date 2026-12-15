import torch
from torch.utils.data import DataLoader

rows = [[1., 2.], [3., 4.]]
features = rows
records = [{"id": name, "features": row} for name, row in zip(("A", "B"), features)]
batch = next(iter(DataLoader(records, batch_size=2)))
values = batch["features"]
print(batch["id"])
if isinstance(values, list):
    print(type(values).__name__, torch.stack(values).tolist(), values[0].dtype)
else:
    print(type(values).__name__, values.tolist(), values.dtype)
