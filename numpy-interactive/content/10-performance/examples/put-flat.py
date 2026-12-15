import numpy as np

table = np.array([[10, 20, 30], [40, 50, 60]])
view = table[:, ::2]
result = np.put(view, [1, 2], [90, 80])
print(view.tolist())
print(table.tolist())
print(result)
