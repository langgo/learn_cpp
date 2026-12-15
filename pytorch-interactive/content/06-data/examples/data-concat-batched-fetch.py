from bisect import bisect_right

from torch.utils.data import ConcatDataset, DataLoader, Dataset


class Shard(Dataset):
    def __init__(self, name, rows):
        self.name = name
        self.rows = rows

    def __len__(self):
        return len(self.rows)

    def __getitem__(self, index):
        print(self.name, "单读", index)
        return self.rows[index]

    def __getitems__(self, indices):
        print(self.name, "批读", indices)
        return [self.rows[index] for index in indices]


class BatchConcat(ConcatDataset):
    def __getitems__(self, indices):
        groups = {}
        for slot, index in enumerate(indices):
            shard = bisect_right(self.cumulative_sizes, index)
            start = self.cumulative_sizes[shard - 1] if shard > 0 else 0
            groups.setdefault(shard, []).append((slot, index - start))

        rows = [None] * len(indices)
        for shard, requests in groups.items():
            values = self.datasets[shard].__getitems__([local for _, local in requests])
            for (slot, _), value in zip(requests, values):
                rows[slot] = value
        return rows


shards = [Shard("左", [10, 11]), Shard("空", []), Shard("右", [20, 21])]
wrapper = BatchConcat(shards)
batch, = DataLoader(wrapper, batch_sampler=[[2, 0, 3, 2]], num_workers=0)
print("交付", batch.tolist())
