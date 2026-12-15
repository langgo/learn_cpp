import numpy as np

values = np.array([[10, 20, 30], [110, 120, 130]])
rng = np.random.default_rng(11)
as_columns = rng.permutation(values, axis=1)
separate = np.empty_like(values)
result = rng.permuted(values, axis=1, out=separate)

print(bool(np.all(as_columns[1] - as_columns[0] == 100)))
print(bool(np.array_equal(np.sort(result, axis=1), values)))
print(result is separate)
