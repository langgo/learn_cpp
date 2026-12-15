import numpy as np

time = np.array([20, 10, 20, 30, 15])
labels = np.array(["a","b","c","d","e"])
cuts = np.array([10, 20, 20, 30])
sorter = np.argsort(time, stable=True)
side = "left"
positions = np.searchsorted(time, cuts, sorter=sorter, side=side)
print(positions.tolist())
print([labels[sorter[lo:hi]].tolist() for lo,hi in zip(positions[:-1],positions[1:])])
