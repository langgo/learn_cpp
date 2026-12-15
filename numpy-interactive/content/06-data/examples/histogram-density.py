import numpy as np

values = np.array([0.0, 0.5, 1.0, 3.0])
boundaries = np.array([0.0, 1.0, 3.0])
counts, _ = np.histogram(values, bins=boundaries)
density, _ = np.histogram(values, bins=boundaries, density=True)
# 密度乘箱宽才是每箱概率。
widths = np.diff(boundaries)
print(counts.tolist())
print(density.tolist())
print(float(density.sum()))
print(float(np.sum(density * widths)))
