from torch.utils.data import DataLoader, Dataset

class Readings(Dataset):
    def __init__(self):
        self.backend_calls = 0
        self.values = [10, 11, 12]

    def __len__(self):
        return len(self.values)

    def __getitem__(self, index):
        return self.values[index]

    def __getitems__(self, indices):
        # 用字典模拟后端排序、去重后返回的结果。
        self.backend_calls += 1
        fetched = {index: self.values[index] for index in sorted(set(indices))}
        return [fetched[index] for index in indices]

data = Readings()
loader = DataLoader(data, batch_sampler=[[2, 0, 2]])
print("组批", next(iter(loader)).tolist())
print("批量读取次数", data.backend_calls)
