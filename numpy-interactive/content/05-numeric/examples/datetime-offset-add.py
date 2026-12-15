import numpy as np

start = np.datetime64("2025-01-31T23:59", "m")
offsets = np.array([-1, 30, 75]).astype("timedelta64[s]")
timestamps = start + offsets
grouped = timestamps.astype("datetime64[m]")
print(timestamps.dtype, timestamps.astype(str).tolist())
print(grouped.dtype, grouped.astype(str).tolist())
