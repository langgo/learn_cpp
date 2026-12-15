import torch
from torch import nn

values = torch.tensor([[1.0], [3.0]])
layer = nn.BatchNorm1d(1, affine=False, momentum=1.0)
with torch.no_grad():
    current = layer(values)
    print("归约两种校正", values.var(dim=0, correction=0).item(),
          values.var(dim=0, correction=1).item())
    print("训练输出", [round(v, 6) for v in current.flatten().tolist()])
    print("运行方差", layer.running_var.item())
    layer.eval()
    print("评估输出", [round(v, 6) for v in layer(values).flatten().tolist()])
