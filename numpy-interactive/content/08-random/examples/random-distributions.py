import numpy as np

rng = np.random.default_rng(42)
uniform = rng.random(size=(2, 3))
normal = rng.normal(loc=10.0, scale=2.0, size=(2, 3))

print("均匀样本形状", uniform.shape)
print("均匀样本全部在 [0, 1) 内", np.all((uniform >= 0) & (uniform < 1)))
print("正态样本形状", normal.shape)
