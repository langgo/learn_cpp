import numpy as np

values = np.array([-3, -1, 0, 2], dtype=np.int32)
calls = 0


def distance(value):
    global calls
    calls += 1
    return abs(value)


operation = np.vectorize(distance, otypes=[np.int32])
result = operation(values)
print("结果", result.tolist())
print("Python 回调次数", calls)
