import numpy as np

amounts = np.array([[14, 6, 3], [20, 4, 2]])
result = np.subtract.reduce(amounts, axis=1)
print(result.tolist())
