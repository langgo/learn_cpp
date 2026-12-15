from torch.utils.data import Dataset, random_split


class Readings(Dataset):
    def __init__(self, values, offset=0):
        self.values = values
        self.offset = offset

    def __len__(self):
        return len(self.values)

    def __getitem__(self, index):
        return self.values[index] + self.offset


initial = Readings([1, 2, 3, 4])
train, validation = random_split(initial, [2, 2])
before = sorted(list(train) + list(validation))
training_offset = 0
train.dataset.offset = training_offset
print("共享", train.dataset is validation.dataset)
print("原始", before)
print("调整后", sorted(list(train) + list(validation)))
