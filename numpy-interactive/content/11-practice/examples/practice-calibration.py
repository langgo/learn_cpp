import numpy as np

first = [int(x) for x in input().split()]
second = [int(x) for x in input().split()]
offsets = [int(x) for x in input().split()]

if not first or not len(first) == len(second) == len(offsets):
    print("形状不匹配")
else:
    matrix = np.array([first, second])
    corrected = matrix + np.array(offsets)
    print(corrected.tolist())
