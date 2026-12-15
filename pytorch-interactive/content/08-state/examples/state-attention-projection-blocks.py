import torch
from torch import nn

query, key, value = (torch.tensor([[x]]) for x in (1., 1., 3.))
attention = nn.MultiheadAttention(1, 1, bias=False, batch_first=True)
rows = [query, key, value]
state = {"in_proj_weight": torch.cat(rows, dim=0),
         "out_proj.weight": torch.ones(1, 1)}
print("载入", attention.load_state_dict(state))
x = torch.tensor([[[0.], [1.]]])
output, weights = attention(torch.ones(1, 1, 1), x, x)
print("注意力权重", [round(v, 6) for v in weights.flatten().tolist()])
print("结果", round(output.item(), 6))
