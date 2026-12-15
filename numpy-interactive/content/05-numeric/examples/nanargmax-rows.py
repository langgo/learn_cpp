import numpy as np

scores = np.array([[np.nan, 5., 5.],
                   [np.nan, np.nan, np.nan],
                   [2., np.nan, 9.]])
present = (~np.isnan(scores)).any(axis=1)
columns = np.full(scores.shape[0], -1, dtype=np.intp)
columns[present] = np.nanargmax(scores[present], axis=1)
print(present.tolist())
print(columns.tolist())
