import torch

readings = torch.tensor([0., -0., -2., 3.], dtype=torch.float32)
counts = readings.to(torch.int16)
flag_before_cast = True
observed = readings if flag_before_cast else counts

reverse_stop = (observed == 0) & torch.signbit(observed)
print("原浮点符号", torch.signbit(readings).tolist())
print("扩大到 float64 后", torch.signbit(readings.double()).tolist())
print("归档整数", counts.tolist())
print("反向停转", reverse_stop.tolist())
