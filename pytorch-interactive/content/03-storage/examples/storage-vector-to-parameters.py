import torch
from torch import nn

layer = nn.Linear(2, 1, bias=False)
values = torch.tensor([1., 4.])
input_row = torch.ones(1, 2)
with torch.no_grad():
    nn.utils.vector_to_parameters(values, layer.parameters())

print("安装后", layer(input_row).item())
values[0] = 10
print("改源向量后", layer(input_row).item())
