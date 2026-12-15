import numpy as np

readings = np.array([1.0, 1e40], dtype=np.float64)
target = np.float64
print(np.isfinite(readings).tolist())
import warnings

with warnings.catch_warnings():
    warnings.simplefilter("ignore", RuntimeWarning)
    converted = np.asarray_chkfinite(readings, dtype=target)
print(converted.dtype.name)
