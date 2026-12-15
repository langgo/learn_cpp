import numpy as np

values = np.array([-7, 7], dtype=np.int64)
divisor = 3
quotient = values // divisor
remainder = values % divisor
print(quotient.tolist())
print(remainder.tolist())
print(np.array_equal(quotient * divisor + remainder, values))
