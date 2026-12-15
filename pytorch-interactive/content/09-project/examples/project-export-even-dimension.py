import torch
from torch import nn

class Packet(nn.Module):
    def forward(self, values):
        return values.reshape(-1, 2, 2).sum(dim=1)

def input_for(rows):
    return torch.arange(rows * 2).reshape(rows, 2)

count = torch.export.Dim("packet_groups", min=2, max=4)
requested_rows = 6
compiled = torch.export.export(Packet(), (input_for(4),), dynamic_shapes=({0: 2 * count},)).module()
print("结果", compiled(input_for(requested_rows)).tolist())
