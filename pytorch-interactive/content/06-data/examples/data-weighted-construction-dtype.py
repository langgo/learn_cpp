import torch
from torch.utils.data import DataLoader, WeightedRandomSampler

dtype = torch.float32
weights = torch.tensor([1., 0.], dtype=dtype)
sampler = WeightedRandomSampler(weights, 2, replacement=True)
loader = DataLoader([101, 303], sampler=sampler, batch_size=2)
first = next(iter(loader))
weights.copy_(weights.new_tensor([0., 1.]))
second = next(iter(loader))
print("是否共用数据", weights.data_ptr() == sampler.weights.data_ptr())
print("两轮样本", first.tolist(), second.tolist())
