import numpy as np

passed = np.array([[True, False, True], [True, True, True], [False, False, False]])
any_passed = np.any(passed, axis=1)
all_passed = np.all(passed, axis=1)
print(any_passed.tolist())
print(all_passed.tolist())
