import torch
from torch import nn


class Center(nn.Module):
    def __init__(self):
        super().__init__()
        self.register_buffer("offset", torch.tensor([1., 2.]))
        self.lookup = {"offset": self.offset}

    def forward(self, readings):
        live = True
        return readings - (self.offset if live else self.lookup["offset"])


model = Center().double()
model.offset.add_(1)
print("登记的偏移", model.offset.dtype, model.offset.tolist())
old = model.lookup["offset"]
print("字典中的偏移", old.dtype, old.tolist())
output = model(torch.tensor([[5., 8.]], dtype=torch.float64))
print("结果", output.dtype, output.tolist())
