import torch

x = torch.tensor([2.])
weight = torch.tensor([3.], requires_grad=True)
with torch.no_grad():
    features = x + 1

score = (features * weight).sum()
score.backward()
print(features.tolist(), weight.grad.tolist())
