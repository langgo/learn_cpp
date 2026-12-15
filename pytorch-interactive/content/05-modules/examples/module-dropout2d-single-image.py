import warnings

import torch
from torch import nn

image = torch.ones(2, 3, 4)
explicit_batch = True
torch.manual_seed(2)
dropout = nn.Dropout2d(.5)
with warnings.catch_warnings(record=True) as caught:
    warnings.simplefilter("always")
    result = dropout(image[None, ...])[0] if explicit_batch else dropout(image)
print("各通道首列", result[:, :, 0].tolist())
print("检测到三维输入警告", any("dropout2d" in str(w.message).lower() for w in caught))
