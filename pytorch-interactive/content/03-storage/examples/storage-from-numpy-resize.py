import numpy as np
import torch

source = np.array([4., 6.], dtype=np.float32)
borrowed = torch.from_numpy(source)
# 先验证两格内可以双向看见写入。
borrowed[0] = 5
print("共享写入", source.tolist())

detach_storage = True
if detach_storage:
    work = torch.empty(3, dtype=borrowed.dtype)
    work[:2].copy_(borrowed)
else:
    work = borrowed.resize_(3)

work[2] = 8
work[0] = 9
print("工作区", work.tolist(), "NumPy 源", source.tolist())
