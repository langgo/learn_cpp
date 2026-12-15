import torch
from torch import nn

layer = nn.Linear(2, 1, bias=False)
with torch.no_grad():
    layer.weight.copy_(torch.tensor([[2., 1.]]))

single = torch.tensor([[2., 3.]])
double = single.to(torch.float64)
use_autocast = True
with torch.autocast(device_type="cpu", dtype=torch.bfloat16, enabled=use_autocast):
    for label, row in [("float32", single), ("float64", double), ("显式转回", double.float())]:
        try:
            result = layer(row)
            print(label, result.item(), result.dtype)
        except RuntimeError as error:
            print(label, type(error).__name__)

print("原有类型", single.dtype, double.dtype, layer.weight.dtype)
