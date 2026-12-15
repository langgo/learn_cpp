import torch
from torch import nn

add_zero = True
layer = nn.MultiheadAttention(1, 1, bias=False, batch_first=True, add_zero_attn=add_zero)
with torch.no_grad():
    layer.in_proj_weight.fill_(1)
    layer.out_proj.weight.fill_(1)
    readings = torch.tensor([[[2.], [8.]], [[4.], [10.]]])
    mask = torch.tensor([[False, True], [True, True]])
    result, weights = layer(torch.zeros(2, 1, 1), readings, readings, key_padding_mask=mask)
print("评分", result.flatten().tolist())
print("权重", weights.squeeze(1).tolist())
print("有限", result.flatten().isfinite().tolist())
