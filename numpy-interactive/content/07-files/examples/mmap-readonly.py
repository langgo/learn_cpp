import numpy as np

from pathlib import Path
from tempfile import TemporaryDirectory

with TemporaryDirectory() as folder:
    path = Path(folder) / "small.npy"
    np.save(path, np.arange(12).reshape(3, 4), allow_pickle=False)
    mapped = np.load(path, mmap_mode="r", allow_pickle=False)
    row = mapped[1]
    print(row.tolist())
    print(np.shares_memory(mapped, row), row.flags.writeable)
    try:
        row[0] = 99
    except ValueError:
        print("ValueError")
    else:
        print(row.tolist())
    del row, mapped
