from io import BytesIO

import numpy as np

points = np.array([[1, 2], [3, 4]], dtype=np.int16)
single = BytesIO()
np.save(single, points, allow_pickle=False)
single.seek(0)
restored = np.load(single, allow_pickle=False)
print(restored.shape, restored.dtype.name, restored.tolist())

shifts = np.array([10, 20])
bundle = BytesIO()
np.savez(bundle, points=points, shifts=shifts, allow_pickle=False)
bundle.seek(0)
with np.load(bundle, allow_pickle=False) as arrays:
    print(sorted(arrays.files))
    print(arrays["points"].tolist(), arrays["shifts"].tolist())
