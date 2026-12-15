import warnings

import torch
from torch import nn
from torch.utils.checkpoint import checkpoint

calibrate = nn.Linear(1, 1, bias=False)
with torch.no_grad():
    calibrate.weight.fill_(2.)
features = torch.tensor([[1.], [3.]])
reentrant = False
with warnings.catch_warnings(record=True) as notes:
    warnings.simplefilter("always")
    loss = checkpoint(calibrate, features, use_reentrant=reentrant).sum()

print("损失和是否记录", loss.item(), loss.requires_grad)
print("有输入求导提示", any("requires_grad" in str(note.message) for note in notes))
if loss.requires_grad:
    loss.backward()
    print("校准层梯度", calibrate.weight.grad.item())
print("输入梯度", features.grad)
