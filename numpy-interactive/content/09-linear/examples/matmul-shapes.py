import numpy as np

matrix = np.array([[1, 2, 3], [4, 5, 6]])
vector = np.array([1, 0, 1])
weights = vector
scores = matrix @ weights

print("一维向量转置后的形状", vector.T.shape)
print("右操作数形状", weights.shape)
print("乘积形状", scores.shape)
print("加权和", scores.tolist())
