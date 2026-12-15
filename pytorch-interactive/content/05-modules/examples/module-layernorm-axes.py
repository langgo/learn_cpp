import torch
from torch import nn

sequence = torch.tensor([[[1.0, 3.0], [5.0, 7.0]]])
per_step = nn.LayerNorm(2, eps=0.0)
per_sequence = nn.LayerNorm((2, 2), eps=0.0)

for layer in (per_step, per_sequence):
    print(tuple(layer.weight.shape), tuple(layer.bias.shape))
    print([round(value, 6) for value in layer(sequence).flatten().tolist()])
