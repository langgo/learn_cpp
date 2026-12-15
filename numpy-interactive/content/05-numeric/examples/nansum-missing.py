import numpy as np

readings = np.array([[2.0, np.nan], [np.nan, np.nan]])
totals = np.nansum(readings, axis=0)
present = (~np.isnan(readings)).sum(axis=0)
print(totals.tolist())
print(present.tolist())
