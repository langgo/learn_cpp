import torch
from torch.utils.data import DataLoader, WeightedRandomSampler

weights = torch.tensor([1., 0.], dtype=torch.float64)
use_batch_draw = True

class LiveSampler:
    def __iter__(self):
        for _ in range(3):
            yield torch.multinomial(weights, 1, replacement=True).item()

sampler = WeightedRandomSampler(weights, 3, replacement=True) if use_batch_draw else LiveSampler()
loader = DataLoader([101, 202], sampler=sampler, batch_size=1, num_workers=0)
active = iter(loader)
print("第一批", next(active).item())
weights.copy_(torch.tensor([0., 1.], dtype=weights.dtype))
print("本轮剩余", [value.item() for value in active])
print("新的一轮", [value.item() for value in loader])
