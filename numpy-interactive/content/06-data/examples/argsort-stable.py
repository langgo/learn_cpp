import numpy as np

names = np.array(["A", "B", "C", "D"])
scores = np.array([80, 70, 80, 60])
order = np.argsort(scores, stable=True)

print(order.tolist())
print(scores[order].tolist())
print(names[order].tolist())
