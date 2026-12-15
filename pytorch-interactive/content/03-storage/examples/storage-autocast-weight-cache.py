import torch
from torch import nn

score = nn.Linear(1, 1, bias=False)
readings = torch.tensor([[3.]])
use_cache = False
with torch.no_grad():
    with torch.autocast("cpu", dtype=torch.bfloat16, cache_enabled=use_cache):
        for value in (2., 4.):
            score.weight.fill_(value)
            result = score(readings)
            print("存储权重与实际分数", score.weight.item(), result.item(),
                  result.dtype)
