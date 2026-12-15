import warnings
import torch

readings = torch.tensor([[1.0], [3.0], [5.0]])
sample = readings.var(dim=0)
print(sample.shape, sample.tolist())

# 每一行只有一项。以项数作分母时，行内没有波动。
with warnings.catch_warnings(record=True) as notices:
    warnings.simplefilter("always", UserWarning)
    rows = readings.var(dim=1, correction=0)
print(rows.shape, rows.tolist())
print("自由度警告", any("degrees of freedom" in str(note.message) for note in notices))
