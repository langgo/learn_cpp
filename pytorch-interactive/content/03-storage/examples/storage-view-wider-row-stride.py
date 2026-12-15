import torch

records = torch.tensor([[10, 20, 99], [30, 40, 98]], dtype=torch.int16)
pair = records[:, :2]
print("切片步长", pair.stride())
pack = True
wire = (pair.contiguous() if pack else pair).view(torch.int32)
print("发送形状", tuple(wire.shape))
print("按原位宽读回", wire.view(torch.int16).tolist())
