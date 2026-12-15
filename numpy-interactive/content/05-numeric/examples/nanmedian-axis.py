import numpy as np

import warnings

data = np.array([[2., np.nan, 6.], [np.nan]*3, [4., 8., 10.]])
with warnings.catch_warnings(record=True) as notices:
    warnings.simplefilter("always", RuntimeWarning)
    medians = np.nanmedian(data, axis=0)
print(medians.tolist())
print([notice.category.__name__ for notice in notices])
