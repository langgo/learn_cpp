import gc
import weakref

import numpy as np
import torch

batch = np.arange(6, dtype=np.float32)
owner = weakref.ref(batch)
sample = batch[2:3]
shared = torch.from_numpy(sample)
keep = shared.clone()

print("三个字节数", batch.nbytes,
      shared.untyped_storage().nbytes(), keep.untyped_storage().nbytes())
del sample, batch
retain_shared = False
if not retain_shared:
    del shared
gc.collect()
print("仍持有原数组", owner() is not None)
print("归档值", keep.tolist())
