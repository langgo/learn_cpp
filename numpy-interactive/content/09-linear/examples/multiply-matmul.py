import numpy as np

left = np.array([[1, 2], [3, 4]])
right = np.array([[2, 0], [1, 2]])

elementwise = left * right
product = left @ right
print("逐元素乘法", elementwise.tolist())
print("矩阵乘法", product.tolist())
