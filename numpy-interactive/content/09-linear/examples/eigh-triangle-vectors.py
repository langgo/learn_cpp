import numpy as np

matrix = np.array([[2., 2.], [1., 2.]])
use = "L"
eigenvalues, eigenvectors = np.linalg.eigh(matrix, UPLO=use)
print(eigenvalues.round(6).tolist())
print(eigenvectors.shape)
print(bool(np.array_equal(matrix, matrix.T)))
