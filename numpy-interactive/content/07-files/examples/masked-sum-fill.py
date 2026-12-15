import numpy as np

data = np.ma.array([[3, 100, 7], [8, 9, 10], [-2, 2, 80]],
                   mask=[[0, 1, 0], [1, 1, 1], [0, 0, 1]], dtype=np.int16)
totals = data.sum(axis=1, dtype=np.int64)
output = totals.astype(np.float64).filled(np.nan)
print(totals.dtype, totals.tolist())
print(output.tolist())
