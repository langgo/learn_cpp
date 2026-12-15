import numpy as np

records = np.array([[10, 11, 12], [20, 21, 22]])
rng = np.random.default_rng(42)
sample_axis = 0
samples = rng.choice(records, size=2, replace=False, axis=sample_axis)

print("抽样形状", samples.shape)
print("不同候选项的数目", np.unique(samples, axis=sample_axis).shape[sample_axis])
