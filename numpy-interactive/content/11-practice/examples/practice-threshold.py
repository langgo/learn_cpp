import numpy as np

values = np.array([int(part) for part in input().split()], dtype=np.int64)
threshold = int(input())
kept = values[values >= threshold]
print(kept.tolist())
print(kept.size)
