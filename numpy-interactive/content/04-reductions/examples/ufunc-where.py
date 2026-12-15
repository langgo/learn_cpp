import numpy as np

done = np.array([12, 8, 12])
planned = np.array([10, 0, 15])

valid = planned > 0
ratios = np.full(done.shape, -1.0)
np.divide(done, planned, out=ratios, where=valid)
print(valid.tolist())
print(ratios.tolist())
