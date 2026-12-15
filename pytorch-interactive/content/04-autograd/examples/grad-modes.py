import torch

x = torch.tensor(3., requires_grad=True)
with torch.no_grad():
    preview = x * x

tracked = x * x
print(x.requires_grad)
print(preview.requires_grad, tracked.requires_grad)
