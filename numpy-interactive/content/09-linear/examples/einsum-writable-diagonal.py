import numpy as np

network = np.array([[[5, 1], [3, 6]], [[8, 2], [3, 9]]])
disabled = np.array([[False, True], [True, False]])
diagonal = np.einsum("...ii->...i", network)
print(diagonal.shape, bool(np.shares_memory(network, diagonal)))
diagonal[disabled] = 0
print(network.tolist())
