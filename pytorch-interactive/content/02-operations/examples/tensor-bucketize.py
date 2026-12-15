import torch

readings = torch.tensor([[9, 10, 19], [20, 50, 51]])
thresholds = torch.tensor([10, 20, 50])
bins = torch.bucketize(readings, thresholds, right=True)
print(bins.tolist())
print(tuple(bins.shape), bins.dtype)
