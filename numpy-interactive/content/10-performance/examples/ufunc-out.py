import numpy as np

data = np.arange(6, dtype=np.int32).reshape(2, 3)
offsets = np.array([10, 20, 30], dtype=np.int32)
buffer = np.empty_like(data)

scaled = np.multiply(data, 3, out=buffer)
shifted = np.add(scaled, offsets, out=scaled)

print("结果仍在预分配缓冲区", shifted is buffer)
print("结果", shifted.tolist())
