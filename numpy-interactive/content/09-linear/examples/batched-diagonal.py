import numpy as np

matrix = np.arange(27).reshape(3, 3, 3)
extracted = np.diagonal(matrix, offset=1, axis1=-2, axis2=-1)
same = np.linalg.diagonal(matrix, offset=1)
print(extracted.shape, extracted.sum(axis=-1).tolist())
print(np.array_equal(extracted, same))
