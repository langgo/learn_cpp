import numpy as np

rng = np.random.default_rng(2026)
number = 8
count = rng.hypergeometric(ngood=4, nbad=3, nsample=5, size=number)
print(count.shape)
print(bool(np.all((2 <= count) & (count <= 4))))
