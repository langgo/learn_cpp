import numpy as np

vector = np.array([1, 1j])
product = vector @ vector
inner = np.vdot(vector, vector)
length = np.linalg.norm(vector)

print(product, inner)
print(round(float(length), 6))
