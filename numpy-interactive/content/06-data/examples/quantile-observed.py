import numpy as np

delay = np.array([10, 20, 20, 100])
target = 0.8
linear = np.quantile(delay, target)
observed = np.quantile(delay, target, method="inverted_cdf")
print(round(float(linear), 6), int(observed))
print(int(np.count_nonzero(delay <= linear)))
print(int(np.count_nonzero(delay <= observed)), int(np.count_nonzero(delay < observed)))
