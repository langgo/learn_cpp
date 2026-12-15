from torch.utils.data import DataLoader, IterableDataset


class ReadingStream(IterableDataset):
    def __iter__(self):
        yield from (18, 20, 21, 19)


dataset = ReadingStream()
loader = DataLoader(dataset, batch_size=2)
for batch in loader:
    print("readings:", batch.tolist())
