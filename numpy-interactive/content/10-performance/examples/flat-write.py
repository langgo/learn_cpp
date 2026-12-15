import numpy as np

table = np.array([[10, 20, 30], [40, 50, 60]])
view = table.T
view.flat[1] = -1
print(view.tolist())
print(table.tolist())
