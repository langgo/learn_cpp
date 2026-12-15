import math

import torch
from torch import nn

attention = nn.MultiheadAttention(2, 2, bias=False, batch_first=True, dtype=torch.float64)
with torch.no_grad():
    identity = torch.eye(2, dtype=torch.float64)
    attention.in_proj_weight.copy_(identity.repeat(3, 1))
    attention.out_proj.weight.copy_(identity)

q = torch.tensor([[[1., 0.]]], dtype=torch.float64)
k = torch.tensor([[[math.log(3), 0.], [0., 0.]]], dtype=torch.float64)
v = torch.tensor([[[4., 0.], [0., 8.]]], dtype=torch.float64)
average = False
output, weights = attention(q, k, v, average_attn_weights=average)
print("权重形状", tuple(weights.shape))
print("权重", [round(w, 4) for w in weights.flatten().tolist()])
print("模块输出", [round(w, 4) for w in output.flatten().tolist()])
