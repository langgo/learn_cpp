import numpy as np

import warnings

readings = np.array([[np.nan, 2.0], [np.nan, np.nan]])
with warnings.catch_warnings(record=True) as notices:
    warnings.simplefilter("always", RuntimeWarning)
    minimum = np.nanmin(readings, axis=1)
print(minimum.tolist())
print([notice.category.__name__ for notice in notices])
