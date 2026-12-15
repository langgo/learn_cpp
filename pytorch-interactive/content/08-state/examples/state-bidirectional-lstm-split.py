import torch
from torch import nn

torch.manual_seed(7)
reference = nn.LSTM(2, 2, bidirectional=True, batch_first=True)
forward = nn.LSTM(2, 2, batch_first=True)
reverse = nn.LSTM(2, 2, batch_first=True)
archive = reference.state_dict()
forward.load_state_dict({name: value for name, value in archive.items() if not name.endswith("_reverse")})
reverse.load_state_dict({name.removesuffix("_reverse"): value
                         for name, value in archive.items() if name.endswith("_reverse")})
x = torch.arange(12.).reshape(2, 3, 2) / 10
h = torch.arange(8.).reshape(2, 2, 2) / 10
c = h + 0.1
flip_time = True
left, (lh, lc) = forward(x, (h[:1], c[:1]))
right, (rh, rc) = reverse(x.flip(1) if flip_time else x, (h[1:], c[1:]))
restored = (torch.cat((left, right.flip(1)), dim=-1), (torch.cat((lh, rh)), torch.cat((lc, rc))))
y, (yh, yc) = reference(x, (h, c))
print("逐时刻、末 h、末 c", [torch.allclose(a, b) for a, b in zip((y, yh, yc), (restored[0], *restored[1]))])
