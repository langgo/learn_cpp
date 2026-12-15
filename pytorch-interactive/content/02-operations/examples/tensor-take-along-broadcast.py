import torch

values = torch.arange(24).reshape(2, 4, 3)
times = torch.tensor([[3, 1], [0, 2]])[:, :, None]
use_take = True
selection = values.take_along_dim(times, dim=1) if use_take else values.gather(1, times)

print("取回形状", tuple(selection.shape))
print("取回读数", selection.tolist())
print("扩展 gather 的输出形状", tuple(values.gather(1, times.expand(-1, -1, 3)).shape))
