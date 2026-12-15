import numpy as np

matrices = np.array([[[2.,9.],[1.,2.]], [[2.,1.],[3.,2.]]])
values = np.linalg.eigvalsh(matrices, UPLO="L")
keep = (values > 0).all(axis=-1)
print(values.shape)
print(values.round(5).tolist())
print(keep.tolist(), matrices[keep].shape)
