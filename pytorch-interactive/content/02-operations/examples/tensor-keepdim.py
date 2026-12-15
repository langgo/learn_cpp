import torch

readings = torch.tensor([[1., 2., 3.], [4., 5., 6.]])
row_mean = readings.mean(dim=1, keepdim=True)
print(tuple(row_mean.shape))
print((readings - row_mean).tolist())
