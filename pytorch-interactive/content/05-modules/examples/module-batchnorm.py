import torch
from torch import nn

norm = nn.BatchNorm1d(1, momentum=1.)
norm(torch.tensor([[2.], [6.]]))
print("训练后", norm.running_mean.item())

norm.eval()
with torch.no_grad():
    norm(torch.tensor([[10.], [14.]]))

print("验证后", norm.running_mean.item())
print(sorted(dict(norm.named_parameters())))
print(sorted(dict(norm.named_buffers())))
