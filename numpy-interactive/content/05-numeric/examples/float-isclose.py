import numpy as np

totals = np.array([0.1 + 0.2, 12.0])
recorded = np.array([0.3, 12.0])
tolerance = 1e-12

print((totals == recorded).tolist())
print(np.isclose(totals, recorded, rtol=0, atol=tolerance).tolist())
print(np.allclose(totals, recorded, rtol=0, atol=tolerance))
