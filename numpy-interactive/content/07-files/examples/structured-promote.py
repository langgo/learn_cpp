import numpy as np

old = np.dtype([("id", ">i2"), ("value", ">f4")])
new = np.dtype([("id", "<i4"), ("value", "<f8")])
combined = np.promote_types(old, new)
records = np.array([(1, 2.5)], dtype=old).astype(combined)
print(combined.fields["id"][0].name, combined.fields["value"][0].name)
print(combined.isnative, records.tolist())
