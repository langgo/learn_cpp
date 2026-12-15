import numpy as np

rows = np.array([(1, 80), (2, 95)], dtype=[("id", "i4"), ("score", "i4")])
scores = rows["score"]
print(scores.shape, np.shares_memory(rows, scores))
scores[0] += 5
print(rows.tolist())
