import numpy as np

a = np.array([[3.0, 1.0], [1.0, 2.0]])
b = np.array([9.0, 8.0])
x = np.linalg.solve(a, b)
residual = a @ x - b

print("解的形状", x.shape)
print("解接近 [2, 3]", np.allclose(x, [2.0, 3.0], rtol=0, atol=1e-12))
print("残差接近零", np.allclose(residual, 0, rtol=0, atol=1e-12))
