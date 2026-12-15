import torch
from torch import nn

wave = torch.tensor([[[1., 3., 2., 0.]]])
_, positions = nn.MaxPool1d(2, stride=1, return_indices=True)(wave)
correction = torch.tensor([[[10., 20., 30.]]])
want = torch.tensor([[[0., 30., 30., 0.]]])
accumulate = True
if accumulate:
    restored = torch.zeros_like(wave).scatter_add_(2, positions, correction)
else:
    restored = nn.MaxUnpool1d(2, stride=1)(correction, positions, output_size=wave.shape)
print("峰值位置", positions.tolist())
# 发生冲突时，验收只核对是否保住了所有待累加的值。
print("保住三份修正", torch.equal(restored, want))
if accumulate:
    print("合计", restored.tolist())
