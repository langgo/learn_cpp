import torch

readings = torch.arange(4, dtype=torch.float32)
external = readings.numpy()
readings.resize_(2)
readings[0] = -7
print("张量", readings.tolist())
print("数组", external.tolist())

readings.resize_(4)
print("恢复原长度", readings.numel())
try:
    readings.resize_(5)
except RuntimeError as error:
    print("扩容诊断", str(error))
else:
    print("新长度", readings.numel())
