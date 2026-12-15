import numpy as np

start = np.array(["2025-05-03T23:55", "2025-05-04T00:20", "NaT"], dtype="datetime64[m]")
end = np.array(["2025-05-04T00:05", "2025-05-04T01:30", "2025-05-04T01:00"], dtype="datetime64[m]")
elapsed = end - start
days = end.astype("datetime64[D]") - start.astype("datetime64[D]")
missing = np.isnat(elapsed)
minimum = np.timedelta64(30, "m")
print(elapsed.dtype, elapsed[~missing].astype(np.int64).tolist())
print(days.dtype, days[~missing].astype(np.int64).tolist())
print(missing.tolist(), ((~missing) & (elapsed >= minimum)).tolist())
