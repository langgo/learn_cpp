import numpy as np

by_region = np.array([[40], [60]])
by_period = np.array([10, 20, 30])
plan = np.choose(0, (by_region, by_period))
print(plan.shape, plan.tolist())
