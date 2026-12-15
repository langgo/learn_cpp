import torch
from torch import nn

# 两条样本各有两个位置，每个位置只有一个特征。
samples = torch.tensor([[[1.], [3.]], [[10.], [14.]]])
batch_first = True
attention = nn.MultiheadAttention(1, 1, bias=False, batch_first=batch_first)
with torch.no_grad():
    # Q 和 K 为零，V 和输出投影保持输入，便于观察平均了哪些数。
    attention.in_proj_weight.copy_(torch.tensor([[0.], [0.], [1.]]))
    attention.out_proj.weight.fill_(1.)
    result, _ = attention(samples, samples, samples)

print("形状", tuple(result.shape))
print("两行结果", result.squeeze(-1).tolist())
