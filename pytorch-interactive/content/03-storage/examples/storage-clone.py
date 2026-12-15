import torch

raw = torch.tensor([10, 20, 30])
working = raw.clone()
working[0] += 1
print(raw.tolist())
print(working.tolist())
