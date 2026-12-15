import numpy as np

records = np.array([[2, 9], [1, 8], [2, 9], [2, 7]])
unique_rows, first = np.unique(records, axis=0, return_index=True)
original_order = records[np.sort(first)]
print(unique_rows.tolist())
print(first.tolist())
print(original_order.tolist())
