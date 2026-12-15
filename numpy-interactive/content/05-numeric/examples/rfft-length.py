import numpy as np

samples = np.array([1., 2., 3.])
bins = np.fft.rfft(samples, n=2)
print(bins.shape)
print(float(bins[0].real))
