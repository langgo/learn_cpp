import numpy as np

design = np.array([[1.0, 0.0], [1.0, 1.0], [1.0, 2.0]])
observed = np.array([1.0, 2.0, 2.0])
coefficients, residual_sums, rank, singular_values = np.linalg.lstsq(design, observed, rcond=None)
# 本例为float64，默认相对阈值还要乘最大奇异值。
relative_cutoff = np.finfo(design.dtype).eps * max(design.shape)
threshold = relative_cutoff * singular_values[0]
print(int(rank))
print(rank == design.shape[1])
print((singular_values > threshold).tolist())
print(singular_values.round(6).tolist())
