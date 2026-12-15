import torch
from torch import nn

requests = torch.tensor([[1., 2.], [-1., 1.]])
context = torch.tensor([[4., 5.]])
layer = nn.Bilinear(2, 2, 1)
with torch.no_grad():
    layer.weight.copy_(torch.tensor([[[2., 0.], [0., 3.]]]))
    layer.bias.fill_(1.)

# 同一行上下文可以作为共享只读视图。
share_context = True
paired = context.expand(requests.shape[0], -1) if share_context else context
print("两个输入的形状", tuple(requests.shape), tuple(paired.shape))
score = layer(requests, paired)
print("分数", tuple(score.shape), score.tolist())
