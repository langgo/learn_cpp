import numpy as np

raw = np.array([[10, -1, -1], [20, 30, -1]])
missing = raw == -1
by_match = raw.copy()
by_address = raw.copy()
first = np.place(by_match, missing, [100, 200])
second = np.putmask(by_address, missing, [100, 200])
print(by_match.tolist(), first)
print(by_address.tolist(), second)
