import torch
from torch import nn


class Shift(nn.Module):
    def __init__(self, offset):
        super().__init__()
        self.offset = offset

    def forward(self, x):
        return x + self.offset


model = Shift(offset=2)
x = torch.tensor([1.0, 4.0])
print(model(x).tolist())
