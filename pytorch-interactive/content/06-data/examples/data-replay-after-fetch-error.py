from torch.utils.data import DataLoader, Dataset

class Records(Dataset):
    def __init__(self):
        self.rows = [0, 10, None, 30, 40, 50]
        self.accesses = []

    def __len__(self):
        return len(self.rows)

    def __getitem__(self, index):
        self.accesses.append(index)
        value = self.rows[index]
        if value is None:
            raise ValueError(f"第 {index} 项缺失")
        return value

records = Records()
loader = DataLoader(records, batch_size=2, shuffle=False, num_workers=0)
active = iter(loader)
print("首批", next(active).tolist())
try:
    next(active)
except ValueError as error:
    print("失败", error, "尝试位置", records.accesses)
records.rows[2] = 20
replay = True
remaining = list(loader if replay else active)
print("接下来", [batch.tolist() for batch in remaining])
