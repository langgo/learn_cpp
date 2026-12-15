import numpy as np

labels = np.array(["B", "A", "B", "C"])
keys, inverse, counts = np.unique(labels, return_inverse=True, return_counts=True)

print(keys.tolist())
print(counts.tolist())
print(inverse.tolist())
print(keys[inverse].tolist())
