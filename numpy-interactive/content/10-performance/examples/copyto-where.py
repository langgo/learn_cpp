import numpy as np

buffer = np.array([9, 9, 9], dtype=np.int64)
readings = np.array([-1.2, 2.0, 3.5])
valid = (readings >= 0) & (readings == np.floor(readings))
# 这里所有源值都有限，且在目标整型可表示的范围内。
converted = readings.astype(buffer.dtype)
np.copyto(buffer, converted, where=valid)
print(valid.tolist(), buffer.tolist())
