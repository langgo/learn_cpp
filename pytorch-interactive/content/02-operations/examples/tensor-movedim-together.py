import torch

source = torch.arange(12).reshape(2, 3, 2)
move_together = True
if move_together:
    result = source.movedim((0, 2), (2, 0))
else:
    result = source.movedim(0, 2).movedim(2, 0)
print("形状", tuple(result.shape))
print("原时刻 0、特征 2、样本 1", source[0, 2, 1].item())
print("新样本 1、特征 2、时刻 0", result[1, 2, 0].item())
