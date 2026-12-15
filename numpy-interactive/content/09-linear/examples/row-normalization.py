import numpy as np

rows = np.array([[3.0, 4.0], [0.0, 2.0]])
lengths = np.linalg.norm(rows, axis=1, keepdims=True)
scaled = rows / lengths
print(lengths.shape)
print(np.round(scaled, 2).tolist())
