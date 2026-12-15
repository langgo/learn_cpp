import numpy as np

first = [float(x) for x in input().split()]
second = [float(x) for x in input().split()]
readings = np.array([first, second])
# 统计每列的有限值个数。仅在个数大于零时计算平均数。
