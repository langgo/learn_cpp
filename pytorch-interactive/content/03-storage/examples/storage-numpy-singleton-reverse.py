import numpy as np
import torch

base = np.array([10., 20., 30., 40.], dtype=np.float32)
reverse_single = base[2:1:-1]
forward_stride = torch.from_numpy(base[::2])
copy_reverse = True
# 单元素反向切片已有 C 连续标志，ascontiguousarray 可以返回原对象。
source = reverse_single.copy() if copy_reverse else np.ascontiguousarray(reverse_single)
print("连续标志与字节步长", bool(source.flags.c_contiguous), source.strides)
try:
    imported = torch.from_numpy(source)
except ValueError as error:
    print("拒绝负步长", "negative" in str(error))
else:
    imported.add_(1.)
    forward_stride.add_(1.)
    print("两路张量的首项", imported[0].item(), forward_stride[0].item())
    print("原数组", base.tolist())
