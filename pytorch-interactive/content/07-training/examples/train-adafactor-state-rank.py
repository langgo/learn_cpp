import torch
from torch import nn

as_matrix = True
g = torch.tensor([[1., 2., 3.], [3., 2., 1.]])
weight = nn.Parameter(torch.ones_like(g if as_matrix else g.flatten()))
optimizer = torch.optim.Adafactor([weight], lr=0.1, weight_decay=0., eps=(1e-8, 1e-3), d=10.)
(weight * g.reshape_as(weight)).sum().backward()
optimizer.step()
history = optimizer.state[weight]
print("参数形状", tuple(weight.shape))
print("统计形状", {key: tuple(value.shape) for key, value in history.items() if key != "step"})
print("更新后的表", [[round(x, 6) for x in row] for row in weight.reshape(2, 3).tolist()])
