import numpy as np

scores = np.array([[4, 7, 3, 9], [8, 5, 1, 6]])
k = 2
candidates = np.argpartition(scores, -k, axis=1)[:, -k:]
values = np.take_along_axis(scores, candidates, axis=1)

order = np.argsort(values, axis=1)[:, ::-1]
ranked_scores = np.take_along_axis(values, order, axis=1)
ranked_columns = np.take_along_axis(candidates, order, axis=1)
print(ranked_scores.tolist(), ranked_columns.tolist())
