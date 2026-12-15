import torch
from torch.utils.data import Dataset


class ReadingDataset(Dataset):
    def __init__(self, rows, labels):
        self.rows = rows
        self.labels = labels

    def __len__(self):
        return len(self.rows)

    def __getitem__(self, index):
        first, second = self.rows[index]
        features = torch.tensor([first, second - first])
        return features, self.labels[index]


dataset = ReadingDataset([(18, 20), (20, 23), (21, 22)], [0, 1, 0])
print("samples:", len(dataset))
for index in range(len(dataset)):
    x, y = dataset[index]
    print(index, x.tolist(), y)
