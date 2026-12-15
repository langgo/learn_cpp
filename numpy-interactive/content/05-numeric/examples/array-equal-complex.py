import numpy as np

before = np.array([complex(np.nan, 1)])
after = np.array([complex(9, np.nan)])
print(bool(np.array_equal(before, after, equal_nan=True)))
parts = (
    np.array_equal(before.real, after.real, equal_nan=True)
    and np.array_equal(before.imag, after.imag, equal_nan=True)
)
print(bool(parts))
