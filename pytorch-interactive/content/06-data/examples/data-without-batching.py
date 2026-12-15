import numpy as np
from torch.utils.data import DataLoader

records = [np.array([4, 7]), np.array([9, 3])]
loader = DataLoader(records, batch_size=None)
for values in loader:
    print(type(values).__name__, tuple(values.shape), values.tolist())
