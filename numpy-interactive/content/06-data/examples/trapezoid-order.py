import numpy as np

t = np.array([0, 2, 1])
flow = np.array([1, 3, 1])
order = np.argsort(t)
result = np.trapezoid(flow, x=t)
print(float(result))
