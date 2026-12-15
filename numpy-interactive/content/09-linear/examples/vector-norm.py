import numpy as np

vector = np.array([-3, 4])
length = np.linalg.norm(vector, ord=2)

print("等于分量绝对值之和", np.isclose(length, np.abs(vector).sum()))
print("等于分量平方和开方", np.isclose(length, np.sqrt(np.sum(vector**2))))
