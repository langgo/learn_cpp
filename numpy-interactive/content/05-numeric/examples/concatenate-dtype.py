import numpy as np

signed = np.array([2**53], dtype=np.int64)
unsigned = np.array([2**53 + 1], dtype=np.uint64)
auto = np.concatenate((signed, unsigned))
if np.any(signed < 0):
    raise ValueError("ID 必须非负")
exact = np.concatenate((signed.astype(np.uint64), unsigned))
print(auto.dtype, [int(value) for value in auto])
print(exact.dtype, exact.tolist())
