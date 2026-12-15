import numpy as np

source = np.arange(10)
even = source[::2]
other = source[1::2]

print(np.shares_memory(even, other))
print(np.may_share_memory(even, other))
even[1] = 99
print(other.tolist())
