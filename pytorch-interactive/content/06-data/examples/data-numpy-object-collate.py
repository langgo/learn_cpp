import numpy as np
from torch.utils.data import DataLoader

source = [(np.array([1., 2.], dtype=object), 1),
          (np.array([3., 4.], dtype=object), 0)]
normalize = True
samples = [(values.astype(np.float32), label)
           for values, label in source] if normalize else source
features, labels = next(iter(DataLoader(samples, batch_size=2)))
print("特征", features.dtype, tuple(features.shape), features.tolist())
print("标签", labels.dtype, tuple(labels.shape), labels.tolist())
