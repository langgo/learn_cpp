import numpy as np

schema = np.dtype([("left", "i4"), ("right", "f4")])
records = np.zeros(2, dtype=schema)
field_type, offset = records.dtype.fields["right"]
print(records.dtype.names, records.dtype.itemsize)
print(field_type.name, offset)
print(records["right"].dtype.names, records["right"].strides)
