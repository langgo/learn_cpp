import numpy as np

matrices = np.array([
    [[4., 0.], [0., 1.], [0., 0.]],
    [[0., 3.], [2., 0.], [0., 0.]],
])
left, spectral, right = np.linalg.svd(matrices, full_matrices=False)
keep = 1
rebuilt = (left[..., :, :keep] * spectral[..., None, :keep]) @ right[..., :keep, :]
print(left.shape, spectral.shape, right.shape)
print(rebuilt.round(6).tolist())
