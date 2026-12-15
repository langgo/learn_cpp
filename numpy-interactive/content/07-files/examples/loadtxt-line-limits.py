import numpy as np

from io import StringIO
import warnings

text = "3 30\n# start\n\n5 50\n# gap\n7 70\n9 90\n"
start = 2
# 某些版本会提示空行不计入 max_rows。在本例只观察读取值。
with warnings.catch_warnings():
    warnings.filterwarnings("ignore", category=UserWarning,
                            message=r"Input line .* contained no data.*")
    data = np.loadtxt(StringIO(text), dtype=int, skiprows=start, max_rows=2)
print(data.tolist())
