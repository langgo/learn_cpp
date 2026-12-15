import numpy as np

from io import StringIO

source = StringIO("sensor,voltage,active\nA07,1250mV,ON\nB12,800mV,OFF\n")
dtype = [("sensor", "U3"), ("volts", "f8"), ("active", "?")]
convert = {
    1: lambda value: int(value.removesuffix("mV")) / 1000,
    2: lambda value: {"ON": True, "OFF": False}[value],
}
rows = np.loadtxt(source, delimiter=",", skiprows=1, dtype=dtype,
                  converters=convert, encoding="utf-8")
print(rows.shape, rows.tolist())
