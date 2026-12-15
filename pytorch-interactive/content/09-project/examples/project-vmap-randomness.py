import torch
from torch import nn

dropout = nn.Dropout(0.5).train()
trials = torch.ones((4, 8))
torch.manual_seed(17)
masked = torch.vmap(dropout, randomness="same")(trials)
patterns = masked != 0

print("各行保留数量", patterns.sum(1).tolist())
print("不同掩码数", patterns.unique(dim=0).shape[0])
