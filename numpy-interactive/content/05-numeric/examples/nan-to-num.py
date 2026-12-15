import numpy as np

values = np.array([0, np.nan, np.inf, -np.inf], dtype=np.float32)
cleaned = np.nan_to_num(values, nan=-1, posinf=9)
print(cleaned[:3].tolist())
print(cleaned[-1] == np.finfo(np.float32).min)
print(np.shares_memory(values, cleaned))
