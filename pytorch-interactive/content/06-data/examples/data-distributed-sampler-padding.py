import torch
from torch.utils.data import DataLoader, DistributedSampler

ids = torch.arange(5)
drop_local_tail = False
observed = []
# 在同一个 CPU 进程依次模拟两个 rank，无需初始化分布式运行时。
for rank in (0, 1):
    sampler = DistributedSampler(ids, num_replicas=2, rank=rank,
                                 shuffle=False, drop_last=False)
    loader = DataLoader(ids, sampler=sampler, batch_size=2, drop_last=drop_local_tail)
    batches = [batch.tolist() for batch in loader]
    print("rank", rank, batches)
    observed.extend(index for batch in batches for index in batch)

unique = sorted(set(observed))
print("实际读取", observed)
print("覆盖全部", unique == ids.tolist())
print("实际读到的平均", round(sum(i + 1 for i in observed) / len(observed), 4))
