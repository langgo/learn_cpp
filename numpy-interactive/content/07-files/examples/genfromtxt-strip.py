import numpy as np

from io import StringIO

text = "1, OK ,4\n2,OK,5"
rows = np.genfromtxt(
    StringIO(text), delimiter=",",
    dtype=[("id", "i4"), ("state", "U4"), ("value", "i4")],
    autostrip=False,
)
print(rows["state"].tolist())
print(rows["id"][rows["state"] == "OK"].tolist())
