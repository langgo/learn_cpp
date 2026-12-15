import torch
from torch import nn

layer = nn.MultiheadAttention(2, 2, batch_first=True)
with torch.no_grad():
    layer.in_proj_weight.copy_(torch.eye(2).repeat(3, 1))
    layer.in_proj_bias.zero_()
    layer.out_proj.weight.copy_(torch.eye(2))
    layer.out_proj.bias.zero_()
query = torch.zeros(2, 1, 2)
key = torch.zeros(2, 2, 2)
value = torch.tensor([[[2., 3.], [5., 7.]], [[11., 13.], [17., 19.]]])
head_mask = torch.tensor([[False, True], [True, False]])
batch_first_mask = True
mask = head_mask.repeat(2, 1) if batch_first_mask else head_mask.repeat_interleave(2, dim=0)
output, _ = layer(query, key, value, attn_mask=mask[:, None, :])
print("遮罩形状", tuple(mask[:, None, :].shape))
print("逐设备输出", output.tolist())
