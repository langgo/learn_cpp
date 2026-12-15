import numpy as np

first = [float(x) for x in input().split()]
second = [float(x) for x in input().split()]
readings = np.array([first, second])
valid = np.isfinite(readings)
counts = valid.sum(axis=0)
totals = np.where(valid, readings, 0.0).sum(axis=0)
means = [
    f"{total / count:.2f}" if count else "-"
    for total, count in zip(totals, counts)
]
print(counts.tolist())
print(" ".join(means))
