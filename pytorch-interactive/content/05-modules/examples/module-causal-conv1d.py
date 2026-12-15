import torch
from torch import nn
from torch.nn import functional as F

signal = torch.tensor([[[1.0, 2.0, 3.0, 4.0]]])
kernel = torch.ones(1, 1, 3)
causal = nn.Conv1d(1, 1, 3, bias=False)
same = nn.Conv1d(1, 1, 3, bias=False, padding="same")
with torch.no_grad():
    causal.weight.copy_(kernel)
    same.weight.copy_(kernel)

def check(values):
    print("左补零", causal(F.pad(values, (2, 0))).flatten().tolist())
    print("same", same(values).flatten().tolist())

check(signal)
changed = signal.clone()
changed[..., -1] = 10
check(changed)
