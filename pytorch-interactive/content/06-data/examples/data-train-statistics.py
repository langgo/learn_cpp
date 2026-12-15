import torch

samples = torch.tensor([[1., 100.], [3., 100.], [99., 101.]])
train, validation = samples[:2], samples[2:]
center = train.mean(dim=0)
scale = train.std(dim=0, correction=0)
divisor = torch.where(scale == 0, 1., scale)
print("训练", ((train - center) / divisor).tolist())
print("验证", ((validation - center) / divisor).tolist())
