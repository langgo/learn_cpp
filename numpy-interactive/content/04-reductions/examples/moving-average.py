import numpy as np

values = np.array([2.0, 4.0, 6.0, 8.0, 10.0])
width = 3
prefix = np.concatenate(([0.0], np.cumsum(values)))
totals = prefix[width:] - prefix[:-width]
averages = totals / width
print(prefix.tolist())
print(averages.shape, averages.tolist())
