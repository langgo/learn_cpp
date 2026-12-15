import torch
from torch import nn

mha = nn.MultiheadAttention(2, 1, batch_first=True, bias=False)
with torch.no_grad():
    basis = torch.eye(2)
    mha.in_proj_weight.copy_(basis.repeat(3, 1))
    mha.out_proj.weight.copy_(basis)
q = torch.tensor([[1., 0.]])
kv = torch.tensor([[2., 3.], [8., 9.]])
keys = torch.tensor([True, False])
pairs = torch.tensor([[False, False]])
remove_query_axis = False
try:
    with torch.no_grad():
        output, _ = mha(q, kv, kv, key_padding_mask=keys,
                        attn_mask=pairs.squeeze(0) if remove_query_axis else pairs)
except AssertionError as error:
    if not remove_query_axis or "attn_mask" not in str(error):
        raise
    print("掩码形状被拒绝", type(error).__name__)
else:
    print("输出", tuple(output.shape), output.tolist())
