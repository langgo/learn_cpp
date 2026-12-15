import numpy as np

rng = np.random.default_rng(42)
rolls = rng.integers(1, 7, size=(2, 3))

print("样本形状", rolls.shape)
print("全部在 [1, 7) 内", np.all((rolls >= 1) & (rolls < 7)))
