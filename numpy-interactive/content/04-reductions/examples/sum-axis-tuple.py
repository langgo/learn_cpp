import numpy as np

data = np.arange(12).reshape(2, 2, 3)
daily_total = data.sum(axis=(0, 2))
print(daily_total.shape)
print(daily_total.tolist())
