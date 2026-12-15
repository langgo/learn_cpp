import numpy as np

scores = np.array([52, 70, 48])
passed = scores >= 60
positions = np.where(passed)
credit = np.where(passed, scores, 0)

print(positions[0].tolist())
print(credit.tolist())
