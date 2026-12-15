import numpy as np

from io import StringIO

text = StringIO('rack,qty\n"rack,west",4\n"rack#east",5\n"rack,west",7\n')
rows = np.loadtxt(
    text, delimiter=",", skiprows=1, comments="#", quotechar='"',
    dtype=[("rack", "U12"), ("qty", "i4")], ndmin=1,
)
selected = rows["rack"] == "rack,west"
print(rows["rack"].tolist())
print(int(np.count_nonzero(selected)), int(rows["qty"][selected].sum()))
