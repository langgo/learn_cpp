import torch
from torch import nn

layer = nn.Conv1d(1, 1, kernel_size=2, bias=False)
with torch.no_grad():
    layer.weight.fill_(1)
add_channel = True
for rows in ([[1., 2., 3.]], [[1., 2., 3.], [10., 20., 30.]]):
    x = torch.tensor(rows)
    result = layer(x.unsqueeze(1)).squeeze(1) if add_channel else layer(x)
    print("结果", tuple(result.shape), result.tolist())
