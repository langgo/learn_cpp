import numpy as np

matrices = np.array([[[1,1],[0,1]], [[0,1],[1,0]], [[1,0],[1,1]]])
powers = np.array([2,3,2])
result = np.empty_like(matrices)
for exponent in np.unique(powers):
    selected = powers == exponent
    result[selected] = np.linalg.matrix_power(matrices[selected], int(exponent))
print(result.shape)
print(result.tolist())
