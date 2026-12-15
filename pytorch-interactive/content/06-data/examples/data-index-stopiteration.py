from torch.utils.data import DataLoader, Dataset, Subset


class Archive(Dataset):
    def __init__(self):
        self.visited = []

    def __len__(self):
        return 6

    def __getitem__(self, position):
        self.visited.append(position)
        if position == 3:
            raise StopIteration
        return 10 * (position + 1)


archive = Archive()
filter_positions = True
dataset = Subset(archive, [0, 1, 2, 4, 5]) if filter_positions else archive
received = [batch.tolist() for batch in DataLoader(dataset, batch_size=2, num_workers=0)]
print("实际访问位置", archive.visited)
print("交付批次", received)
