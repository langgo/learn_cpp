import numpy as np

counts = np.array([7, 9], dtype=np.int16)
rates = np.array([0.25, 0.75], dtype=np.float32)
floating = np.common_type(counts, rates)
promoted = np.result_type(counts, rates)
print(floating.__name__, promoted.name)
