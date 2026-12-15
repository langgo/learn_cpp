import torch
from torch import nn
from torch.nn import functional as F

q = torch.zeros((1, 2, 1))
k = torch.zeros((1, 3, 1))
v = torch.tensor([[[2.], [6.], [10.]]])
blocked = torch.tensor([[False, True, False], [True, False, False]])
mha = nn.MultiheadAttention(1, 1, bias=False, batch_first=True)
with torch.no_grad():
    for parameter in mha.parameters():
        parameter.fill_(1.)
    reference, _ = mha(q, k, v, attn_mask=blocked, need_weights=False)

q_heads, k_heads, v_heads = (item.unsqueeze(1) for item in (q, k, v))
allow = ~blocked
actual = F.scaled_dot_product_attention(q_heads, k_heads, v_heads, attn_mask=allow)
print("原模块", reference.flatten().tolist())
print("函数式", actual.flatten().tolist())
