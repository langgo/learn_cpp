from torch.utils.data import DataLoader, IterableDataset

class Readings(IterableDataset):
    def __iter__(self):
        yield from (17, 23, 42)

loader = DataLoader(Readings(), batch_size=None, num_workers=0, shuffle=False)
try:
    print("预计条数", len(loader))
except TypeError:
    print("没有可查询的长度")

count = 0
for reading in loader:
    count += 1
    print("读数", reading)
print("实际条数", count)
