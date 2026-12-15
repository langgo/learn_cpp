import numpy as np

data = np.arange(12).reshape(2, 2, 3)
changed = data.swapaxes(1, 2)
flattened = changed.reshape(2, 6)
print(changed.shape)
print(flattened.tolist())
