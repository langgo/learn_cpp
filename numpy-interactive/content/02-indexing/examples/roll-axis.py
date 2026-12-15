import numpy as np

data = np.array([[10, 11, 12], [20, 21, 22]])
rolled = np.roll(data, 1, axis=-1)
delayed = np.full_like(data, -1)
delayed[:, 1:] = data[:, :-1]
print(rolled.tolist())
print(delayed.tolist())
