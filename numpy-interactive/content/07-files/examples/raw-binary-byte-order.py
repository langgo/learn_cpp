import numpy as np

from pathlib import Path
from tempfile import TemporaryDirectory

table = np.array([[1, 2], [3, 4]], dtype="<i2")
read_dtype = "<i2"
with TemporaryDirectory() as directory:
    raw = Path(directory) / "readings.bin"
    saved = Path(directory) / "readings.npy"
    table.tofile(raw)
    np.save(saved, table, allow_pickle=False)
    from_raw = np.fromfile(raw, dtype=read_dtype)
    from_saved = np.load(saved, allow_pickle=False)

print(from_raw.shape, from_raw.tolist())
print(from_saved.shape, from_saved.tolist())
