import numpy as np

design = np.ones((3, 2))
observed = np.array([2.0, 3.0, 4.0])
coefficients = np.linalg.lstsq(design, observed, rcond=None)[0]
# 预测相同的系数对，仍可能具有不同的L2范数。
another = np.array([0.0, 3.0])
print(coefficients.round(6).tolist())
print(np.allclose(design @ coefficients, design @ another))
print(np.isclose(np.linalg.norm(coefficients), np.linalg.norm(another)))
print(round(float(np.sum(coefficients**2)), 6), float(np.sum(another**2)))
