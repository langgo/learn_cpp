import torch
from torch.utils.data import DataLoader

def trace(visit, isolated):
    torch.manual_seed(317)
    generator = torch.Generator().manual_seed(42) if isolated else None
    val = DataLoader(torch.arange(5), batch_size=2, shuffle=False,
                     num_workers=0, generator=generator)
    train = DataLoader(torch.arange(20), batch_size=4, shuffle=True)
    list(train)
    before = torch.get_rng_state()
    if visit:
        list(val)
    unchanged = torch.equal(before, torch.get_rng_state())
    return unchanged, torch.cat(list(train)), torch.rand(4)

visit = trace(True, True)
skip = trace(False, True)
baseline = trace(True, False)
print(baseline[0], visit[0])
print(torch.equal(visit[1], skip[1]), torch.equal(visit[2], skip[2]))
