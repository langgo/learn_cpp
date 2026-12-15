import numpy as np

schema = np.dtype([("sensor", "U2"), ("reading", "f8")])
records = np.array([("A1", 10.5), ("B2", 8.0)], dtype=schema)

print(records.shape, records.dtype.names)
print(records["sensor"].tolist())
print(records["reading"].dtype.name, records["reading"].tolist())
