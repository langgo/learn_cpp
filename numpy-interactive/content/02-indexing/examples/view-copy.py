import numpy as np

values = np.array([12, 15, 13])
portion = values[:2]
print(np.shares_memory(values, portion))
portion[0] = 99
print(values.tolist())
