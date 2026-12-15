import numpy as np

table = np.array([[10, 11], [20, 21], [30, 31]])
# 这张表的每个整数都用于选择源数组的一行。
rows = np.array([[2, 0], [1, 2]])
result = table[rows]

print(rows.shape, result.shape)
print(result[0].tolist())
