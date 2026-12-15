import numpy as np

direction = -1.0
matrix = np.array([[0.0, direction], [1.0, 0.0]])
values, vectors = np.linalg.eig(matrix)

print(values.shape, vectors.shape)
print(values.dtype, vectors.dtype)
print("最大虚部绝对值", float(np.max(np.abs(values.imag))))
# 每一列分别乘自己的特征值。
print(np.allclose(matrix @ vectors, vectors * values))
