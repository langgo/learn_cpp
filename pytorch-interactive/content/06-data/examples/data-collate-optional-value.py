import torch
from torch.utils.data import DataLoader

rows = [{"value": None}, {"value": 0.}, {"value": 3.}]


def assemble(batch):
    values = [row["value"] for row in batch]
    # 在填补缺测值之前记录哪些位置确实有观测。
    observed = torch.tensor([value is not None for value in values], dtype=torch.bool)
    filled = torch.tensor([0. if value is None else value for value in values])
    return {"value": filled, "observed": observed}


loader = DataLoader(rows, batch_size=2, collate_fn=assemble)
for batch in loader:
    print({name: column.tolist() for name, column in batch.items()})
