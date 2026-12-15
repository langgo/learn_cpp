import numpy as np
import torch

raw = np.array([1, 2, 3], dtype=np.int32)
reversed_view = raw[::-1]
print(reversed_view.strides[0] < 0)
tensor = torch.from_numpy(reversed_view.copy())
print(tensor.tolist())
