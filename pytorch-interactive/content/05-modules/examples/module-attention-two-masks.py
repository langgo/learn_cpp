import torch
from torch import nn

readings = torch.tensor([[[2.0], [80.0], [6.0]], [[5.0], [90.0], [99.0]]])
valid = torch.tensor([[True, False, True], [True, False, False]])
module = nn.MultiheadAttention(1, 1, bias=False, batch_first=True)

# 查询、键都为零，让尚可读取的值拥有相同权重。
with torch.no_grad():
    module.in_proj_weight.copy_(torch.tensor([[0.0], [0.0], [1.0]]))
    module.out_proj.weight.fill_(1)

steps = torch.arange(3)
future = steps[None, :] > steps[:, None]
with torch.no_grad():
    result, _ = module(readings, readings, readings, attn_mask=future,
                       key_padding_mask=~valid)
value = result.squeeze(-1)
summary = value.masked_fill(~valid, 0).sum(1) / valid.sum(1)
print("模块输出", value.tolist())
print("有效时点均值", summary.tolist())
