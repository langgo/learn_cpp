import numpy as np

from io import StringIO

rows = np.genfromtxt(
    StringIO("id,temp\nA,\nB,nan\nC,10\n"),
    delimiter=",", names=True, usemask=True,
    dtype=[("id", "U1"), ("temp", "f8")], encoding="utf-8",
)
temp = rows["temp"]
missing = np.ma.getmaskarray(temp)
finite = np.isfinite(temp.data)
print(temp.data.tolist(), missing.tolist())
print(temp.compressed().tolist())
print(rows["id"][~missing & ~finite].tolist())
