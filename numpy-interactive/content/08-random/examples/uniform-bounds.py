import numpy as np

rng = np.random.default_rng(7)
low = np.array([0.0, 10.0, 20.0])
high = low + 1.0
single = rng.uniform(low, high)
batches = rng.uniform(low, high, size=(2, 3))

print(single.shape, batches.shape)
# 只比较区间，避免依赖每次随机取到的值。
print(np.all((batches >= low) & (batches < high)))
