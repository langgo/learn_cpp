import numpy as np

readings = np.array([[10., 20., 30.], [30., 50., 70.]])
weights = np.array([[1., 1., 0.], [0., 2., 2.]])
means, totals = np.average(readings, axis=1, weights=weights, returned=True, keepdims=True)
print(means.shape, totals.shape)
print(means.tolist(), totals.tolist())
print(float(np.average(means, weights=totals)))
