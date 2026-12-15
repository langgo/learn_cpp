import numpy as np

readings = np.array([[np.nan, 7., np.nan, 5.],
                     [2., np.nan, 8., np.nan]])
strict = np.maximum.accumulate(readings, axis=1)
on_record = np.fmax.accumulate(readings, axis=1)
print(strict.tolist())
print(on_record.tolist())
