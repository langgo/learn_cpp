import numpy as np

from copy import deepcopy

rng = np.random.default_rng(42)
rng.integers(0, 100, size=3)

# 保存的是已经抽过一批之后的位置。
checkpoint = deepcopy(rng.bit_generator.state)
first = rng.random(4)
rng.integers(0, 100, size=10)
rng.bit_generator.state = checkpoint
repeated = rng.random(4)

print(first.shape, repeated.shape)
print(np.array_equal(first, repeated))
