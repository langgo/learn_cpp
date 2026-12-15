import torch
from torch.utils.data import DataLoader, Dataset, Subset


class Readings(Dataset):
    def __len__(self):
        return 3

    def __getitem__(self, index):
        if not isinstance(index, int):
            raise TypeError("需要单个整数下标")
        return torch.tensor([10, 20, 30])[index]


chosen = Subset(Readings(), [2, 0])
positions = [0, 1]
manual = [chosen[i].item() for i in positions]
print("手工读取", manual)
print("自动组批", next(iter(DataLoader(chosen, batch_size=2))).tolist())
