from torch.utils.data import DataLoader, Dataset


class VibrationRecords(Dataset):
    def __init__(self):
        self.samples = {"A-11": 8, "B-26": 3, "C-04": 5}

    def __len__(self):
        return len(self.samples)

    def __getitem__(self, key):
        return self.samples[key]


records = VibrationRecords()
use_business_keys = True
# 显式采样列表向 Dataset 传递它定义的字符串键。
keys = ["C-04", "A-11", "B-26"] if use_business_keys else None
loader = DataLoader(records, sampler=keys, batch_size=2)
try:
    print("复核批", [batch.tolist() for batch in loader])
except KeyError as error:
    print("实际收到的键", error.args[0], type(error.args[0]).__name__)
