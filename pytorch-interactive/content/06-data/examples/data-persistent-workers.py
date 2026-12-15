from torch.utils.data import DataLoader, Dataset

class Readings(Dataset):
    def __init__(self):
        self.epoch = 0

    def __len__(self):
        return 3

    def __getitem__(self, key):
        if isinstance(key, tuple):
            epoch, index = key
        else:
            epoch, index = self.epoch, key
        return 10 * epoch + index

def main():
    data = Readings()
    loader = DataLoader(
        data, num_workers=1, multiprocessing_context="spawn",
        batch_size=None, persistent_workers=True,
    )
    print("首次", list(loader))
    data.epoch = 1
    print("改主对象后", list(loader))
    del loader

    keys = [(0, i) for i in range(len(data))]
    tagged = DataLoader(
        data, sampler=keys, num_workers=1, multiprocessing_context="spawn",
        batch_size=None, persistent_workers=True,
    )
    print("标签 0", list(tagged))
    keys[:] = [(1, i) for i in range(len(data))]
    print("标签 1", list(tagged))

if __name__ == "__main__":
    main()
