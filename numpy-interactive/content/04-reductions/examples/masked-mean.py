import numpy as np

import warnings

readings = np.array([[2., 4., 6.], [10., 20., 30.]])
wanted = np.array([[True], [False]])
counts = np.broadcast_to(wanted, readings.shape).sum(axis=1)
with warnings.catch_warnings(record=True) as caught:
    warnings.simplefilter("always", RuntimeWarning)
    averages = readings.mean(axis=1, where=wanted)
print(counts.tolist(), averages.tolist())
print(any("Mean of empty slice" in str(w.message) for w in caught))
