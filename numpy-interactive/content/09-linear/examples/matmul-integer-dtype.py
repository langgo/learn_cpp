import numpy as np

readings = np.array([[100, 100]], dtype=np.int8)
weights = np.array([[2], [2]], dtype=np.int8)
narrow = readings @ weights

# 在乘加前转换两个输入。
wide_type = np.int64
wide = readings.astype(wide_type) @ weights.astype(wide_type)
print(narrow.dtype, narrow.tolist())
print(wide.dtype, wide.tolist())
