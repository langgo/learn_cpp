import numpy as np
import torch

source = np.array([1., 2.], dtype=np.float32)
tensor = torch.from_numpy(source)
tensor[0] = 8
print(source.tolist())
print(tensor.tolist())
