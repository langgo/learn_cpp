import numpy as np

data = np.arange(12, dtype=np.int32).reshape(4, 3)
offsets = np.array([10, 20, 30], dtype=np.int32)
expanded = np.broadcast_to(offsets, data.shape)
result = data + expanded

print("偏移原数组的字节数", offsets.nbytes)
print("偏移视图的逻辑字节数", expanded.nbytes)
print("偏移视图的步长", expanded.strides)
print("偏移视图可写", expanded.flags.writeable)
print("偏移视图共享原数组内存", np.shares_memory(expanded, offsets))
print("相加结果的字节数", result.nbytes)
print("相加结果共享数据数组内存", np.shares_memory(result, data))
