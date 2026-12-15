import numpy as np

table = np.array([[0, 1, 2, 3], [4, 5, 6, 7], [8, 9, 10, 11]])
rows = [0, 2]
cols = [1, 3]
paired = table[rows, cols]
grid = table[np.ix_(rows, cols)]
print(paired.shape, paired.tolist())
print(grid.shape, grid.tolist())
