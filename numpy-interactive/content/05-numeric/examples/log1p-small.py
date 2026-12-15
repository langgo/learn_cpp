import numpy as np

delta = np.array([-1e-20, 1e-20], dtype=np.float64)
direct = np.log(1 + delta)
accurate = np.log1p(delta)
print(direct.tolist())
print(np.sign(accurate).tolist())
