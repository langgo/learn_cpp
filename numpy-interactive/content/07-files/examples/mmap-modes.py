import numpy as np

from pathlib import Path
from tempfile import TemporaryDirectory

with TemporaryDirectory() as folder:
    path = Path(folder) / "values.npy"
    np.save(path, np.array([2, 4]), allow_pickle=False)
    mapped = np.load(path, mmap_mode="c", allow_pickle=False)
    mapped[0] = 9
    mapped.flush()
    print(mapped.tolist())
    print(np.load(path, allow_pickle=False).tolist())
    del mapped
