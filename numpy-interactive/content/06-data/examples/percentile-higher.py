import numpy as np

data = np.array([[8, 2, 6, 4], [3, 3, 9, 1]])
levels = [25, 50, 75]
linear = np.percentile(data, levels, axis=1)
choice = np.percentile(data, levels, axis=1, method="higher")
print(linear.shape, linear.tolist())
print(choice.shape, choice.tolist())
