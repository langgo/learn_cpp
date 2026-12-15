import torch
from torch.utils.data import DataLoader

rows = [{"temperature": 2}, {"temperature": 5, "humidity": 8}]
print("默认字段", list(next(iter(DataLoader(rows, batch_size=2)))))
try:
    next(iter(DataLoader(rows[::-1], batch_size=2)))
except KeyError as error:
    print("反序缺键", str(error))

def collate(batch):
    return {
        "temperature": torch.tensor([row["temperature"] for row in batch]),
        "humidity": torch.tensor([row.get("humidity", 0) for row in batch]),
        "has_humidity": torch.tensor(["humidity" in row for row in batch]),
    }

fixed = next(iter(DataLoader(rows, batch_size=2, collate_fn=collate)))
print("完整批次", {name: value.tolist() for name, value in fixed.items()})
