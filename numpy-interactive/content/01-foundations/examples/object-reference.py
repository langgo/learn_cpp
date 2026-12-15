import numpy as np

rows = [[1, 2], [3]]
objects = np.array(rows, dtype=object)
rows[0].append(9)
print(objects.shape, objects.dtype.name)
print(objects[0])
print(objects[0] is rows[0])
