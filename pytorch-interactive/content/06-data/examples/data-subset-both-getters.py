from torch.utils.data import DataLoader, Subset

class Adjusted(Subset):
    def __getitem__(self, index):
        return super().__getitem__(index) + 1

    def __getitems__(self, indices):
        return [self[index] for index in indices]

raw = [10, 20, 30]
data = Adjusted(raw, [2, 0])
print("单条", data[0])
print("自动组批", next(iter(DataLoader(data, batch_size=2))).tolist())
print("底表", raw)
