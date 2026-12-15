import torch

readings = torch.tensor([[12, 5], [16, 9]])
keep_axis = True
# 交给读取方的每份结果仍应保留列轴。
columns = readings.split(1, dim=1) if keep_axis else readings.unbind(dim=1)
print("形状", [tuple(col.shape) for col in columns])
print("末列", columns[-1].tolist())
