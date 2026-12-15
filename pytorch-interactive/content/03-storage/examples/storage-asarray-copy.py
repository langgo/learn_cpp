import torch
cache = torch.tensor([1.0, 2.0, 3.0])
sources = (cache[1:], torch.tensor([4.0, 5.0], dtype=torch.float64))
for source in sources:
    work = torch.asarray(source, dtype=torch.float32, copy=True)
    work.add_(10)
    print(work.tolist(), work.dtype)
print(cache.tolist(), sources[1].tolist())
