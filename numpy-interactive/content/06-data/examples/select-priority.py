import numpy as np

readings = np.array([[np.nan, -5., 120., 80.], [60., 59., 100., 0.]])
invalid = ~np.isfinite(readings) | (readings < 0) | (readings > 100)
conditions = [invalid, readings >= 80, readings >= 60]
codes = [-1, 2, 1]
status = np.select(conditions, codes, default=0)
print(status.tolist())
