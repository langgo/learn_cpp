import numpy as np

data = np.array([-1.25, 2.5, 3.75])
fraction = np.full(3, np.nan)
whole = np.full(3, -99.)
keep = [True, False, True]
result = np.modf(data, out=(fraction, whole), where=keep)
print(fraction.tolist())
print(whole.tolist())
print(result[0] is fraction, result[1] is whole)
