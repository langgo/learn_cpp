import numpy as np

data = np.array([[7, 2], [9, 8]])
hits = [(index, int(value)) for index, value in np.ndenumerate(data) if value > 7]
print(hits)
print(data.ndim)
