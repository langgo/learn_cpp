import numpy as np

from numpy.lib.recfunctions import repack_fields

schema = np.dtype([("id", "S3"), ("xy", np.int16, (2,))])
source = np.array([(b"A07", (3, 4)), (b"B12", (5, 6))], dtype=schema)
selected = source[["xy"]]
packed = repack_fields(selected)
selected["xy"][0, 1] = 9
print(selected.dtype.itemsize, packed.dtype.itemsize)
print(source["xy"].tolist())
print(packed["xy"].tolist())
