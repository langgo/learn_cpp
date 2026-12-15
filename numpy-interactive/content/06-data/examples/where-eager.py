import numpy as np

def source(name, value):
    print(name)
    return value

mask = np.array([True, True])
result = np.where(mask, source("true source", 1), source("false source", 0))
print(result.tolist())
