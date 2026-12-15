import numpy as np

design = np.ones((3, 2))
observed = np.array([2.0, 3.0, 4.0])
coefficients, residual_sums, rank, singular_values = np.linalg.lstsq(design, observed, rcond=None)
# 直接验算预测误差，不能把空的返回信息当作零误差。
squared_error = np.sum((design @ coefficients - observed)**2)
print(int(rank))
print(residual_sums.round(6).tolist())
print(round(float(squared_error), 6))
