import numpy as np

from numpy.lib.stride_tricks import sliding_window_view

samples = np.arange(6).reshape(3, 2)
windows = sliding_window_view(samples, 2, axis=0)
snapshot = windows.copy()
samples[1, 0] = 20
print(windows.shape, windows.flags.writeable)
print(windows[:, 0, :].tolist())
print(snapshot[:, 0, :].tolist())
