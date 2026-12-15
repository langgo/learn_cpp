import torch
from torch import nn

old = nn.Sequential(nn.Conv2d(2, 8, 1), nn.PixelShuffle(2))
with torch.no_grad():
    old[0].weight.copy_(torch.arange(1., 17.).reshape(8, 2, 1, 1))
    old[0].bias.copy_(torch.tensor([1., 2., 3., 4., -1., -2., -3., -4.]))
source = old.state_dict()

use_tile = True

class Expanded(nn.Module):
    def __init__(self):
        super().__init__()
        self.up = nn.ConvTranspose2d(2, 2, 2, stride=2, bias=False)
        self.register_buffer("bias_tile", torch.zeros(1, 2, 2, 2))

    def forward(self, data):
        tile = self.bias_tile if use_tile else self.bias_tile[:, :, :1, :1].expand_as(self.bias_tile)
        return self.up(data) + tile.repeat(1, 1, data.size(-2), data.size(-1))

current = Expanded()
kernel = source["0.weight"][:, :, 0, 0].reshape(2, 2, 2, 2).permute(3, 0, 1, 2)
current.load_state_dict({"up.weight": kernel, "bias_tile": source["0.bias"].reshape(1, 2, 2, 2)})
for data in (torch.zeros(1, 2, 1, 2), torch.arange(4.).reshape(1, 2, 1, 2)):
    print("首通道", current(data)[0, 0].tolist(), "一致", torch.equal(current(data), old(data)))
