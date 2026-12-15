import numpy as np

times = np.array([[100, 101, 101], [100, 104, 102], [100, 101, 103]], dtype=np.int64)
left, right = times[:, :-1], times[:, 1:]
ordered = np.less(left, right)
print(ordered.tolist())
print(np.logical_and.reduce(ordered, axis=1).tolist())
