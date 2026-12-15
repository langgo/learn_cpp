import numpy as np

raw = ["A12", np.nan, "nan"]
dtype = np.dtypes.StringDType(na_object=np.nan)
text = np.array(raw, dtype=dtype)
prefix = np.array("id:", dtype=dtype)
result = np.strings.add(prefix, text)
print(result.tolist())
