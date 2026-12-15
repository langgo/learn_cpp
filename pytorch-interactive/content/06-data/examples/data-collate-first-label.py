import torch
from torch.utils.data import DataLoader

def collate(rows):
    ids, labels = [], []
    for name, label in rows:
        if (type(label) is int and label in (0, 1)) or label in ("0", "1"):
            ids.append(name)
            labels.append(int(label))
        else:
            raise ValueError(f"{name} 的标签无效")
    return ids, torch.tensor(labels, dtype=torch.int64)

rows = [("b", 0), ("a", "1")]
batcher = collate
batch = next(iter(DataLoader(rows, batch_size=2, collate_fn=batcher)))
print("记录和标签", batch[0], batch[1].tolist(), batch[1].dtype)
