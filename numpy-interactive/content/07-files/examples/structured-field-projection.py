import numpy as np

from numpy.lib.recfunctions import structured_to_unstructured

data = np.array([(11,9,4), (12,8,7)], dtype=[("id","i4"), ("flag","i4"), ("score","i4")])
visible = data[["id","score"]]
visible["score"][0] = 5

print(visible.dtype.itemsize, int(data["score"][0]))
print(visible.view(np.int32).reshape(-1,3).tolist())
print(structured_to_unstructured(visible).tolist())
