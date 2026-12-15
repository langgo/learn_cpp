import numpy as np

records = np.array(
    [(2, 80.0), (1, 80.0), (3, 60.0)],
    dtype=[("id", "i4"), ("score", "f8")],
)
by_record = np.argsort(records, order="score", stable=True)
by_score = np.argsort(records["score"], stable=True)

print(records["id"][by_record].tolist())
print(records["id"][by_score].tolist())
