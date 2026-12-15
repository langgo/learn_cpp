import numpy as np

first = np.array([1, 2], dtype="datetime64[2h]")
second = np.array([1, 2], dtype="datetime64[90m]")
combined_type = np.result_type(first.dtype, second.dtype)
merged = np.concatenate((first, second), dtype=combined_type)
print(merged.dtype, merged.astype(str).tolist())
print(merged.astype(np.int64).tolist())
