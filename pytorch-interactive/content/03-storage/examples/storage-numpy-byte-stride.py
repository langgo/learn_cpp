import numpy as np
import torch

record_type = np.dtype([("flag", "u1"), ("reading", "f4")], align=False)
records = np.array([(0, 1.5), (1, 2.5)], dtype=record_type)
column = records["reading"]
print("列的 dtype、元素字节数、步长", column.dtype, column.itemsize, column.strides)
copy_first = True
readings = torch.from_numpy(column.copy() if copy_first else column)
readings[0] = 9
print("原报文读数", column.tolist(), "工作区", readings.tolist())
