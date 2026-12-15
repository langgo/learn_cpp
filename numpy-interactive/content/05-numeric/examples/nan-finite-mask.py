import numpy as np

readings = np.array([12.0, np.nan, np.inf, 8.0])
missing = np.isnan(readings)
finite = np.isfinite(readings)

print((readings == np.nan).tolist())
print(missing.tolist())
print(finite.tolist())
print(float(np.nanmean(readings)))
print(float(readings[finite].mean()))
