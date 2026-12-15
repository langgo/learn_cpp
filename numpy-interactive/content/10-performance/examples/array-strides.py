import numpy as np

values = np.arange(12, dtype=np.int32).reshape(3, 4)
view = values.T

print("原数组步长", values.strides)
print("视图步长", view.strides)
print("视图是 C 连续、F 连续", view.flags.c_contiguous, view.flags.f_contiguous)
print("视图共享原数组内存", np.shares_memory(values, view))
