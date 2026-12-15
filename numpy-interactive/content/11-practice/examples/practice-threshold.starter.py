import numpy as np

values = np.array([int(part) for part in input().split()], dtype=np.int64)
threshold = int(input())
# 用布尔条件选择读数，再打印结果及数量。
