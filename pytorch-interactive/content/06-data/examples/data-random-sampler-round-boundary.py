import torch
from torch.utils.data import DataLoader, RandomSampler

records = [10, 20, 30]
sampler = RandomSampler(records, replacement=False, num_samples=8,
                        generator=torch.Generator().manual_seed(1))
keep_rounds = True
if keep_rounds:
    order = list(sampler)
    batches = [part[start:start + 2]
               for i in range(0, len(order), len(records))
               for part in (order[i:i + len(records)],)
               for start in range(0, len(part), 2)]
    loader = DataLoader(records, batch_sampler=batches)
else:
    loader = DataLoader(records, sampler=sampler, batch_size=2)

print([batch.tolist() for batch in loader])
