import torch

local = torch.Generator().manual_seed(7)
local_before = local.get_state()
begin = torch.random.get_rng_state()

with torch.random.fork_rng(devices=[]):
    sample = torch.rand(3)
    torch.rand(3, generator=local)

print("默认流恢复", torch.equal(begin, torch.random.get_rng_state()))
print("局部流恢复", torch.equal(local_before, local.get_state()))
print("默认值回放", torch.equal(sample, torch.rand(3)))
