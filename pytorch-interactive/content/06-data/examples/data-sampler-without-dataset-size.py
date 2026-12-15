from torch.utils.data import DataLoader, Dataset


class ById(Dataset):
    records = {1: 10, 3: 30, 4: 40}

    def __getitem__(self, key):
        return self.records[key]


use_manifest = True
manifest = [3, 1, 4] if use_manifest else None
loader = DataLoader(ById(), batch_size=2, sampler=manifest)
print("加载器已构造")
batches = iter(loader)
print("已创建迭代器")
first = next(batches)
print("批数", len(loader))
print("已交付", [first.tolist()] + [batch.tolist() for batch in batches])
