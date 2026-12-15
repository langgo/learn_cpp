import numpy as np

labels = np.array([5, 5, 2, 2, 2, 7])
changes = np.diff(labels) != 0
starts = np.concatenate(([0], np.flatnonzero(changes) + 1))
lengths = np.diff(np.concatenate((starts, [labels.size])))

print(labels[starts].tolist())
print(starts.tolist(), lengths.tolist())
