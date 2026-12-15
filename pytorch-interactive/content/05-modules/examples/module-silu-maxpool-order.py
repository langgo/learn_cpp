import torch
from torch import nn

x = torch.tensor([[[-4., -2., 1., 2.]]], requires_grad=True)
activation = nn.SiLU()
pool = nn.MaxPool1d(2, stride=2)
activate_first = True
output = pool(activation(x)) if activate_first else activation(pool(x))
print("响应", [round(v, 6) for v in output.flatten().tolist()])
output[0, 0, 0].backward()
print("有梯度的时刻", x.grad[0, 0].nonzero().flatten().tolist())
