import numpy as np

matrices = np.array([[[2.,0.],[0.,3.]], [[1.,2.],[3.,4.]], [[0.,0.],[0.,3.]]])
signs, logs = np.linalg.slogdet(matrices)
result = np.zeros_like(logs)
np.exp(logs, out=result, where=signs != 0)
result *= signs
print(signs.tolist())
print(logs.round(6).tolist())
print(result.round(6).tolist())
