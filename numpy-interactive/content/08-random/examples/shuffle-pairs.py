import numpy as np

rng = np.random.default_rng(21)
features = np.array([[0, 10], [1, 11], [2, 12], [3, 13]])
labels = np.array([0, 1, 2, 3])
order = rng.permutation(len(labels))
shuffled_features = features[order]
shuffled_labels = labels[order]
print(np.array_equal(shuffled_features[:, 0], shuffled_labels))
print(np.shares_memory(features, shuffled_features))
