import torch
from torch import nn

table = nn.Embedding(3, 2, padding_idx=0)
with torch.no_grad():
    table.weight.fill_(1.)

result = table(torch.tensor([0, 1, 1]))
result.sum().backward()
print(result.tolist())
print(table.weight.grad.tolist())
