import numpy as np

scores = np.array([[80, 70, 90], [65, 95, 75]])
order = np.argsort(scores, axis=1, stable=True)
columns = order[:, -1:]
best = np.take_along_axis(scores, columns, axis=1)

print(columns.shape, columns.tolist())
print(best.shape, best.tolist())
