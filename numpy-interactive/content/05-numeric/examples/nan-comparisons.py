import numpy as np

values = np.array([1.0, np.nan, -1.0])
negative = values < 0
nonnegative = values >= 0
print(negative.tolist())
print(nonnegative.tolist())
print((~negative).tolist())
