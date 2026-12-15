import numpy as np

readings = np.arange(10).reshape(5, 2)
batches = np.array_split(readings, 2, axis=0)
for batch in batches:
    print(batch.shape, batch.tolist())
