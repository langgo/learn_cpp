import numpy as np

times = np.array([70, 35, 55, 20, 60, 30])
result = np.partition(times, kth=2)
partitioned = times if result is None else result
print(result is None)
print(int(partitioned[2]))
print(np.sort(partitioned[3:]).tolist())
