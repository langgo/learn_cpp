import numpy as np

from io import StringIO

text = "Batch ID,Temp! C\n101,20\n102,25"
records = np.genfromtxt(
    StringIO(text), delimiter=",", dtype=np.int64, names=True,
    case_sensitive="lower", replace_space="_", deletechars="!",
)
print(records.dtype.names)
print(records[records.dtype.names[1]].tolist())
