import numpy as np

readings = np.array([4.0, np.nan, np.inf])
valid = np.isfinite(readings)
with np.errstate(invalid="ignore"):
    multiplied = np.sum(readings * valid)

selected = np.sum(readings, where=valid)
filled = np.sum(np.where(valid, readings, 0.0))
print(multiplied, selected, filled)
