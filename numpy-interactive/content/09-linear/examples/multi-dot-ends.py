import numpy as np

weights = np.array([1., 2.])
transform = np.diag([2., 3.])
inputs = np.array([4., 5.])
result = np.linalg.multi_dot([weights, transform, inputs])
print(np.shape(result), float(result))
