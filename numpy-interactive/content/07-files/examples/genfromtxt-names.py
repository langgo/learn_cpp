import numpy as np

from io import StringIO

csv = StringIO("id,station\n10,West\n11,Wes\n12,East\n")
data = np.genfromtxt(
    csv, delimiter=",", names=True, encoding="utf-8",
    dtype=[("id", "i4"), ("station", "U3")],
)

print(data.shape, data.dtype.names)
print(data["station"].tolist())
print(data["id"][data["station"] == "Wes"].tolist())
