import torch
from torch import nn

scores = torch.tensor([2., -2., 1.])
binary = torch.tensor([1., 0., 0.])
map_signs = True
target = 2 * binary - 1 if map_signs else binary
margin = nn.SoftMarginLoss(reduction="none")(scores, target)
bce = nn.BCEWithLogitsLoss(reduction="none")(scores, binary)
print("间隔损失", [round(v, 4) for v in margin.tolist()])
print("与 BCE 对照", torch.allclose(margin, bce))
