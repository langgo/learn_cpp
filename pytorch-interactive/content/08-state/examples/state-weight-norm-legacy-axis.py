import torch
from torch import nn
from torch.nn.utils.parametrizations import weight_norm

legacy = {
    "bias": torch.tensor([1.0, -1.0]),
    "weight_g": torch.tensor([[10.0, 6.0, 26.0]]),
    "weight_v": torch.tensor([[3.0, 0.0, 12.0], [4.0, 2.0, 5.0]]),
}
dimension = 1
layer = weight_norm(nn.Linear(3, 2), dim=dimension)
print("目标增益形状", tuple(layer.parametrizations.weight.original0.shape))
try:
    layer.load_state_dict(legacy, strict=True)
except RuntimeError as error:
    print("增益形状不匹配", "size mismatch for parametrizations.weight.original0" in str(error))
else:
    print("新版键", list(layer.state_dict()))
    print("权重", layer.weight.tolist())
    print("单位输入分数", layer(torch.ones(1, 3)).tolist())
