import numpy as np

values = np.array([12, 15, 13])
selected = values >= 13
print(selected.tolist())
print(values[selected].tolist())
