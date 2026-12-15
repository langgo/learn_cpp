import numpy as np

unsigned = np.array([2**63], dtype=np.uint64)
signed = np.array([-1], dtype=np.int64)
result = unsigned + signed
exact = int(unsigned[0]) + int(signed[0])
print(result.dtype)
print(int(result[0]) - exact)
