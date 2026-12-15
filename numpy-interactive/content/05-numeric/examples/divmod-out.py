import numpy as np

quantities = np.array([10, 17], dtype=np.int32)
capacity = np.array([3, 4], dtype=np.int32)
buffer = np.empty_like(quantities)
quotient, remainder = np.divmod(quantities, capacity, out=(buffer, None))
print(quotient.tolist(), remainder.tolist())
print(quotient.dtype, remainder.dtype)
print(quotient is buffer)
