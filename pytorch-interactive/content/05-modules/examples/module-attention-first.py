import torch
from torch import nn

query = torch.zeros(1, 1, 1)
keys = torch.zeros(1, 2, 1)
values = torch.tensor([[[2.0], [6.0]]])
attention = nn.MultiheadAttention(embed_dim=1, num_heads=1,
                                  batch_first=True, bias=False)
with torch.no_grad():
    attention.in_proj_weight.fill_(1)
    attention.out_proj.weight.fill_(1)
    output, weights = attention(query, keys, values)

print("读取权重", weights.flatten().tolist())
print("输出", output.flatten().tolist())
