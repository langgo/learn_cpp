import torch
from torch import nn

batch = torch.tensor([[[2.0, 4.0, 0.0]], [[0.0, 6.0, 0.0]]])
lengths = torch.tensor([2, 3])
valid = torch.arange(3)[None, None, :] < lengths[:, None, None]
pool = nn.AvgPool1d(3, stride=1, padding=1, count_include_pad=False)
print("普通平均", pool(batch).squeeze(1).tolist())

window_values = pool(batch.masked_fill(~valid, 0))
window_fraction = pool(valid.float())
denominator = torch.where(window_fraction > 0, window_fraction, 1.0)
result = torch.where(valid, window_values / denominator, 0.0)
print("有效平均", result.squeeze(1).tolist())
