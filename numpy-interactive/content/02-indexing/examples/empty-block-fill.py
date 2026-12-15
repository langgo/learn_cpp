import numpy as np

result = np.empty((3, 2), dtype=np.int32)
result[:2] = [[1, 10], [2, 20]]
result[2:] = [[3, 30]]
print(result.shape)
print(result.tolist())
