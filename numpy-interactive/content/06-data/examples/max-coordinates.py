import numpy as np

scores = np.array([[8, 9, 7], [9, 6, 9]])
best = scores.max()
positions = np.argwhere(scores == best)
print(int(best), int(np.argmax(scores)))
print(positions.shape, positions.tolist())
