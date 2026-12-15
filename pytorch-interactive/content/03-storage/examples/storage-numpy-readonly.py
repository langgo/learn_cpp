import warnings

import numpy as np
import torch

base = np.array([3, 5], dtype=np.int64)
raw = base.view()
raw.flags.writeable = False
borrow = True
with warnings.catch_warnings(record=True) as notices:
    warnings.simplefilter("always")
    observed = torch.from_numpy(raw if borrow else raw.copy())

work = torch.from_numpy(raw.copy())
base[0] = 8
work[1] = 9
print("出现只读警告", any("not writable" in str(item.message) for item in notices))
print("观察张量", observed.tolist())
print("原视图与工作张量", raw.tolist(), work.tolist())
