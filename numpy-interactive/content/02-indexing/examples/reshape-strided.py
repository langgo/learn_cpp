import numpy as np

samples = np.arange(12, dtype=np.int32)[::2]
flattened = samples.ravel()
reshaped = samples.reshape(-1)
print(np.shares_memory(samples, flattened), np.shares_memory(samples, reshaped))
samples[0] = 99
print(flattened[0], reshaped[0])
