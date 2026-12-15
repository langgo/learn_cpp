import torch

a = torch.quantize_per_tensor(torch.tensor([0., 1., 2.]), 0.5, 4, torch.qint8)
b = torch.quantize_per_tensor(torch.tensor([2., 4., 6.]), 1.0, 2, torch.qint8)
print("编码相同", torch.equal(a.int_repr(), b.int_repr()))
compare_values = True
if compare_values:
    left, right = a.dequantize(), b.dequantize()
else:
    left, right = a.int_repr(), b.int_repr()
print("比较数据", left.tolist(), right.tolist())
print("判断", torch.equal(left, right))
