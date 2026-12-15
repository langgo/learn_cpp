import numpy as np

template = np.array([[1], [1j]])
signals = np.array([[1, 1], [1j, -1j]])
scores = np.linalg.vecdot(template, signals, axis=0)
print(scores.shape, scores.tolist())
print(int(np.argmax(np.abs(scores))))
