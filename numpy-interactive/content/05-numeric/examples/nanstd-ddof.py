import numpy as np

import warnings

readings = np.array([[2.0, 4.0, np.nan], [3.0, np.nan, np.nan]])
valid = np.sum(~np.isnan(readings), axis=1)
with warnings.catch_warnings(record=True) as notices:
    warnings.simplefilter("always", RuntimeWarning)
    deviation = np.nanstd(readings, axis=1, ddof=1)
print(valid.tolist())
print(np.round(deviation, 6).tolist())
print([notice.category.__name__ for notice in notices])
