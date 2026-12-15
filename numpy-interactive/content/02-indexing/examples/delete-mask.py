import numpy as np

data = np.array([[10, 20, 30], [11, 21, 31]])
names = np.array(["温度", "湿度", "气压"])
bad = np.array([False, True, False])
repaired = np.delete(data, bad, axis=1)
print(repaired.tolist(), names[~bad].tolist())
print(data[:, bad].tolist())
