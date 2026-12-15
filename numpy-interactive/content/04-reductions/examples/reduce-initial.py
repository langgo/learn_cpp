import numpy as np

changes = np.array([[2, 4, 6], [10, 20, 30]])
valid = np.array([True, False, True])
axis = 1
subtotal = np.add.reduce(changes, axis=axis, where=valid, initial=10)
print(subtotal.tolist())
print(int(subtotal.sum()))
