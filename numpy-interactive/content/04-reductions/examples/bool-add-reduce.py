import numpy as np

occupied = np.array([True, False, True, False])
pairwise = np.add(occupied, occupied)
count = np.add.reduce(occupied)
collapsed = np.add.reduce(occupied, dtype=np.bool_)
print(pairwise.dtype, pairwise.tolist())
print(count.dtype == np.dtype(np.intp), int(count))
print(collapsed.dtype, bool(collapsed))
