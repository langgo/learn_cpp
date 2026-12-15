import numpy as np

rows = iter([(1, 10), (2, 20), (3, 30)])
row_type = np.dtype((np.int16, (2,)))
preview = np.fromiter(rows, dtype=row_type, count=2)
remaining = np.fromiter(rows, dtype=row_type, count=-1)
print(preview.dtype, preview.shape, preview.tolist())
print(remaining.dtype, remaining.shape, remaining.tolist())
