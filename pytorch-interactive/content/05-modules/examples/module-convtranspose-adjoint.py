from io import BytesIO

import torch
from torch import nn

conv = nn.Conv1d(2, 3, 3, stride=2, padding=1, bias=False, dtype=torch.float64)
with torch.no_grad():
    conv.weight.copy_(torch.arange(18).reshape(3, 2, 3) / 10)

archive = BytesIO()
torch.save(conv.state_dict(), archive)
archive.seek(0)
extra = 1
transpose = nn.ConvTranspose1d(3, 2, 3, stride=2, padding=1,
                               output_padding=extra, bias=False, dtype=torch.float64)
transpose.load_state_dict(torch.load(archive, weights_only=True))

sample = torch.arange(12, dtype=torch.float64).reshape(1, 2, 6) / 10
feedback = (torch.arange(9, dtype=torch.float64).reshape(1, 3, 3) - 4) / 10
predicted, redistributed = conv(sample), transpose(feedback)
print("权重形状", tuple(transpose.weight.shape))
print("前后形状", tuple(predicted.shape), tuple(redistributed.shape))
print("两边内积", round((predicted * feedback).sum().item(), 6),
      round((sample * redistributed).sum().item(), 6))
