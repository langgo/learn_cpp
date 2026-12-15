from torch.utils.data import ChainDataset, DataLoader, IterableDataset


class Segment(IterableDataset):
    def __init__(self, readings):
        self.readings = readings

    def __len__(self):
        return len(self.readings)

    def __iter__(self):
        return iter(self.readings)


segments = [Segment([10]), Segment([20, 21])]
sources = segments
loader = DataLoader(ChainDataset(sources), batch_size=2)
print("预计批数", len(loader))
for _ in range(2):
    print("读取", [batch.tolist() for batch in loader])
