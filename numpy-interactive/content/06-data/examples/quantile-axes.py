import numpy as np

data = np.array([[0,8,16], [18,6,10], [16,20,4]])
limits = np.quantile(data, [.25,.75], axis=1, method="linear", keepdims=True)
inside = (data >= limits[0]) & (data <= limits[1])
print(limits.shape)
print(limits.tolist())
print(inside.tolist())
