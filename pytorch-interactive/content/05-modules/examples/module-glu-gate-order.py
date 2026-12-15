import torch
from torch import nn

# 每行布局是 [值0, 门0, 值1, 门1]。
rows = torch.tensor([[2., 0., 4., 0.], [8., 0., 6., 0.]])
order = [0, 2, 1, 3]
gate = nn.GLU(dim=-1)
print("重排后", rows[:, order].tolist())
print("门控结果", gate(rows[:, order]).tolist())
