import numpy as np

site = np.array(["B", "A", "A", "B", "A"])
score = np.array([3, 0, 7, 3, 7], dtype=np.uint8)
record = np.array([35, 20, 29, 19, 22])
order = np.lexsort((-score.astype(np.int16), site))
ordered_sites = site[order]
first = np.concatenate(([True], ordered_sites[1:] != ordered_sites[:-1]))
print(order.tolist())
print(record[order[first]].tolist())
