import torch
from torch.utils.data import DataLoader, Dataset
class Records(Dataset):
    def __init__(self, features, labels):
        self.features = features
        self.labels = dict(labels)
        for sample_id, _ in features:
            if sample_id not in self.labels:
                raise ValueError(f"missing label: {sample_id}")

    def __len__(self):
        return len(self.features)

    def __getitem__(self, position):
        sample_id, values = self.features[position]
        return sample_id, torch.tensor(values), self.labels[sample_id]

data = Records([(30,[3.]),(10,[1.]),(20,[2.])], [(10,1),(20,0),(30,1)])
for sample_id, values, label in DataLoader(data, sampler=[2, 0, 2], batch_size=None):
    print(sample_id, values.tolist(), label)
