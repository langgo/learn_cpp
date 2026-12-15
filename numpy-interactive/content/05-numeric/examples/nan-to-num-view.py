import numpy as np

raw = np.array([[10., np.nan], [11., np.inf], [12., -np.inf],
                [13., 120.]])
readings = raw[:, 1]
clean = np.nan_to_num(readings, copy=False, nan=-999., posinf=100.,
                      neginf=-100.)
print(clean is readings)
print(np.shares_memory(clean, raw))
print(raw.tolist())
