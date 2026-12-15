import numpy as np

from io import BytesIO

source = np.asfortranarray([[1,2,3], [4,5,6]])
file = BytesIO()
np.save(file, source)
file.seek(0)
restored = np.load(file)
hits = np.flatnonzero(restored.ravel(order="K") >= 5)
coords = np.unravel_index(hits, restored.shape, order="F")
print(restored.flags.f_contiguous)
print(hits.tolist())
print(restored[coords].tolist())
