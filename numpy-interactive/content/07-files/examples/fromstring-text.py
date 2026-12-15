import numpy as np

text = "12,  7,\t9"
values = np.fromstring(text, dtype=np.int64, sep=",")
print(values.shape, values.tolist())
