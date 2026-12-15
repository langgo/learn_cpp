import numpy as np

signals = np.ones((2, 1, 3, 4), dtype=np.int32)
maps = np.ones((5, 4, 6), dtype=np.int32)
products = signals @ maps
print(products.shape)
print(products[0, 0, 0, 0])
