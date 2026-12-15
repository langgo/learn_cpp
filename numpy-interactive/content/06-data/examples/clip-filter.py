import numpy as np

values = np.array([-5.0, 0.0, 5.0, 10.0, 100.0])
lower = -15
upper = 25
clipped = np.clip(values, lower, upper)
filtered = values[(values >= lower) & (values <= upper)]
print(clipped.tolist(), float(clipped.mean()))
print(filtered.tolist(), float(filtered.mean()))
