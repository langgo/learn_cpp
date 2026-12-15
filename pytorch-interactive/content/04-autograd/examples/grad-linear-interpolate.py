import torch
from torch.nn import functional as F

position = 1
for match in (True, False):
    readings = torch.tensor([[[2.0, 6.0]]], dtype=torch.float64, requires_grad=True)
    output = F.interpolate(readings, size=4, mode="linear", align_corners=match)
    chosen = output[0, 0, position]
    chosen.backward()
    print("对齐端点", match, "输出形状", tuple(output.shape))
    print("选中值", round(chosen.item(), 6))
    print("原输入梯度", [round(v, 6) for v in readings.grad.flatten().tolist()])
