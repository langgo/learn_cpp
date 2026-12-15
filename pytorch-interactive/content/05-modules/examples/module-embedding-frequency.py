import torch
from torch import nn

ids = torch.tensor([0, 0, 1, 0, 2])

def row_grad(scale, chunks):
    layer = nn.Embedding(4, 1, scale_grad_by_freq=scale)
    for chunk in chunks:
        layer(chunk).sum().backward()
    return layer.weight.grad.flatten().tolist()

print("普通整批", row_grad(False, [ids]))
print("按频次缩放", row_grad(True, [ids]))

chunks = [ids[:3], ids[3:]]
print("两次查表后累积", row_grad(True, chunks))
