import torch
from torch.utils.data import DataLoader, RandomSampler

rows = torch.arange(6)
separate_seeds = True


def visit(loader_seed):
    loader_source = torch.Generator().manual_seed(loader_seed)
    # 为真实抽样单独指定随机流。
    if separate_seeds:
        sample_source = torch.Generator().manual_seed(7)
        sampler = RandomSampler(rows, generator=sample_source)
        loader = DataLoader(rows, batch_size=2, sampler=sampler, generator=loader_source)
    else:
        loader = DataLoader(rows, batch_size=2, shuffle=True, generator=loader_source)
    return torch.cat(list(loader)).tolist()


first = visit(13)
second = visit(29)
print(first)
print(second)
print("样本顺序相同", first == second)
