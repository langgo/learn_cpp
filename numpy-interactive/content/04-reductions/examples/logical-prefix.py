import numpy as np

passed = np.array([[True, True, False, True],
                   [False, True, True, True],
                   [True, True, True, True]])
all_until = np.logical_and.accumulate(passed, axis=1)
alarm_since = np.logical_or.accumulate(~passed, axis=1)
prefix_count = all_until.sum(axis=1)
first_failure = np.full(passed.shape[0], -1)
failed = prefix_count < passed.shape[1]
first_failure[failed] = prefix_count[failed]
print(all_until.tolist())
print(alarm_since.tolist())
print(first_failure.tolist())
print(np.any(~passed, axis=1).tolist())
