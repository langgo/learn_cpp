import torch

readings = torch.tensor([40000., 2.], dtype=torch.float16)
scale = torch.tensor(2., dtype=torch.float32)
left = readings.float()
result = left * scale
print("输入形状", tuple(left.shape), tuple(scale.shape))
print("结果", result.dtype, result.tolist())

wider = readings * scale.reshape(1)
print("一维倍率的对照", wider.dtype, wider.tolist())
