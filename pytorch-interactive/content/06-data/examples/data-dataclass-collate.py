from dataclasses import dataclass

import torch
from torch.utils.data import DataLoader

@dataclass
class Sample:
    feature: torch.Tensor
    target: int

def collate(samples):
    features = torch.stack([sample.feature for sample in samples])
    targets = torch.tensor([sample.target for sample in samples])
    return features, targets

samples = [Sample(torch.tensor([2., 5.]), 0), Sample(torch.tensor([6., 7.]), 1)]
group = collate
loader = DataLoader(samples, batch_size=2, collate_fn=group)
features, targets = next(iter(loader))
print("特征", features.tolist())
print("标签", targets.tolist(), targets.dtype)
