import numpy as np

x = np.array([0.0, 1.0, 2.0])
y = np.array([1.0, 2.0, 2.0])
design = np.column_stack((np.ones_like(x), x))
coefficients = np.linalg.lstsq(design, y, rcond=None)[0]
prediction = design @ coefficients
residual = prediction - y
print(coefficients.shape, coefficients.round(6).tolist())
print(prediction.round(6).tolist())
print(round(float(np.sum(residual**2)), 6))
