import torch
from torch import nn

values = torch.tensor([[[0.0, 0.0], [2.0, 2.0],
                        [0.0, 0.0], [6.0, 6.0]]])
changed = values.clone()
changed[:, 0] += 10
norm = nn.GroupNorm(2, 4, affine=False)
before = norm(values)
after = norm(changed)

print("原通道符号", before[0, :, 0].sign().tolist())
print("新通道符号", after[0, :, 0].sign().tolist())
print("组 0 与组 1 各自保持", torch.equal(before[:, :2], after[:, :2]),
      torch.equal(before[:, 2:], after[:, 2:]))
