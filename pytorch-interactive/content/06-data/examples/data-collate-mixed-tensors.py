import torch
from torch.utils.data import DataLoader, default_collate

data = [(torch.tensor([1, 2], dtype=torch.int16), 0),
        (torch.tensor([3, 4], dtype=torch.int16), 1),
        (torch.tensor([5.5, 6.5], dtype=torch.float32), 0),
        (torch.tensor([7, 8], dtype=torch.int16), 1),
        (torch.tensor([9, 10], dtype=torch.int16), 0)]
normalize = True


def as_float(rows):
    converted = [(values.to(torch.float32), label) for values, label in rows]
    return default_collate(converted)


loader = DataLoader(data, batch_size=2, shuffle=False, num_workers=0,
                    collate_fn=as_float if normalize else None)
for features, labels in loader:
    print("特征", tuple(features.shape), features.dtype, features.tolist())
    print("标签", labels.dtype, labels.tolist())
print("源 dtype", [row[0].dtype for row in data])
